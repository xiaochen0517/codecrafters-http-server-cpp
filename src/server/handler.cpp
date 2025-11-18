#include <fstream>
#include <sstream>
#include <filesystem>

#include "server/handler.hpp"
#include "util/str_util.hpp"
#include "server/http_router.hpp"
#include "server/route_macros.hpp"

void register_routes()
{
    REGISTER_ROUTE("/echo", "GET", req, config, {
        HttpRequestBaseInfo base_info = req.get_base_info();
        if (base_info.path_segments.size() != 2)
        {
            return HttpResponse(HttpStatusCode::NOT_FOUND, "Path for echo must be /echo/{message}");
        }
        return HttpResponse(HttpStatusCode::OK, base_info.path_segments[1]);
    });

    REGISTER_ROUTE("/hello", "GET", req, config, {
        std::cout << req.get_base_info().path << std::endl;
        return HttpResponse(HttpStatusCode::OK, "text/plain", "Hello, World!");
    });

    REGISTER_ROUTE("/user-agent", "GET", req, config, {
        auto headers = req.get_headers();
        if (headers.find("User-Agent") != headers.end())
        {
            return HttpResponse(HttpStatusCode::OK, headers["User-Agent"]);
        }
        else
        {
            return HttpResponse(HttpStatusCode::OK, "No User-Agent header found");
        }
    });

    REGISTER_ROUTE("/files", "GET", req, config, {
        HttpRequestBaseInfo base_info = req.get_base_info();
        std::string current_response_content_type = HttpResponseContentType::APPLICATION_OCTET_STREAM;
        HttpResponse response(HttpStatusCode::NOT_FOUND, current_response_content_type, "Not Found Specified File");
        // 获取文件路径
        if (base_info.path_segments.size() >= 2 && !base_info.path_segments[1].empty())
        {
            std::vector<std::string> file_paths;
            for (size_t i = 1; i < base_info.path_segments.size(); ++i)
            {
                file_paths.push_back(base_info.path_segments[i]);
            }
            std::string full_path = PathUtil::append_paths(config.directory, file_paths);
            std::cout << "Reading file from: '" << full_path << "'\n";
            // 读取文件内容
            std::ifstream file(full_path, std::ios::in | std::ios::binary);
            if (file)
            {
                std::ostringstream ss;
                ss << file.rdbuf();
                response = HttpResponse(HttpStatusCode::OK, current_response_content_type, ss.str());
            }
        }
        return response;
    });

    REGISTER_ROUTE("/files", "POST", req, config, {
        HttpRequestBaseInfo base_info = req.get_base_info();
        if (base_info.path_segments.size() != 2 || base_info.path_segments[1].empty())
        {
            return HttpResponse(HttpStatusCode::NOT_FOUND, "No file name specified in path");
        }
        std::string file_name = base_info.path_segments[1];
        if (req.get_content_length() == 0)
        {
            return HttpResponse(HttpStatusCode::BAD_REQUEST, "No file content provided");
        }
        const std::string &file_content = req.get_body();
        std::vector<std::string> file_paths;
        for (size_t i = 1; i < base_info.path_segments.size() - 1; ++i)
        {
            file_paths.push_back(base_info.path_segments[i]);
        }
        std::string full_path = PathUtil::append_paths(config.directory, file_paths);
        std::cout << "Uploading file to: '" << full_path << "'\n";
        // 列出文件夹中的所有文件
        for (const auto &entry : std::filesystem::directory_iterator(config.directory))
        {
            std::cout << "File: '" << entry.path().filename().string() << "'\n";
        }
        // 检查文件是否已存在
        if (std::filesystem::exists(full_path))
        {
            return HttpResponse(HttpStatusCode::BAD_REQUEST, "File already exists");
        }
        // 创建并写入文件
        std::ofstream file(full_path, std::ios::out | std::ios::binary);
        if (!file)
        {
            return HttpResponse(HttpStatusCode::INTERNAL_SERVER_ERROR, "Failed to create file");
        }
        file.write(file_content.c_str(), file_content.size());
        file.close();
        return HttpResponse(HttpStatusCode::CREATED, "File uploaded successfully");
    });
}
