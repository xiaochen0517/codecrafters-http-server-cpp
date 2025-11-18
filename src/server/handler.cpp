#include <fstream>
#include <sstream>

#include "server/handler.hpp"
#include "util/str_util.hpp"
#include "server/route_macros.hpp"

HttpResponse DefaultHandler::handle(HttpRequest &request, ServerConfig &config)
{
    HttpRequestBaseInfo base_info = request.get_base_info();
    HttpResponse response(HttpStatusCode::NOT_FOUND, "");
    if (base_info.path_segments.empty())
    {
        response = HttpResponse(HttpStatusCode::OK, "Welcome to my HTTP server!");
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "hello"))
    {
        response = HttpResponse(HttpStatusCode::OK, "text/plain", "Hello, World!");
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "echo"))
    {
        if (base_info.path_segments.size() != 2)
        {
            response = HttpResponse(HttpStatusCode::NOT_FOUND, "Path for echo must be /echo/{message}");
        }
        else
        {
            response = HttpResponse(HttpStatusCode::OK, base_info.path_segments[1]);
        }
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "user-agent"))
    {
        auto headers = request.get_headers();
        if (headers.find("User-Agent") != headers.end())
        {
            response = HttpResponse(HttpStatusCode::OK, headers["User-Agent"]);
        }
        else
        {
            response = HttpResponse(HttpStatusCode::OK, "No User-Agent header found");
        }
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "files"))
    {
        std::string current_response_content_type = HttpResponseContentType::APPLICATION_OCTET_STREAM;
        response = HttpResponse(HttpStatusCode::NOT_FOUND, current_response_content_type, "Not Found Specified File");
        // 获取文件路径
        if (base_info.path_segments.size() >= 2 && !base_info.path_segments[1].empty())
        {
            std::string file_path = "";
            for (size_t i = 1; i < base_info.path_segments.size(); ++i)
            {
                file_path += "/";
                file_path += base_info.path_segments[i];
            }
            std::string full_path = config.directory + file_path;
            // 读取文件内容
            std::ifstream file(full_path, std::ios::in | std::ios::binary);
            if (file)
            {
                std::ostringstream ss;
                ss << file.rdbuf();
                response = HttpResponse(HttpStatusCode::OK, current_response_content_type, ss.str());
            }
        }
    }
    return response;
}

class DefaultController
{
public:
    // 方式一：使用宏直接定义路由处理函数
    HTTP_METHOD("/aaaa", "GET")
    {
        HttpResponse resp(HttpStatusCode::OK, "You have reached /aaaa via GET");
        return resp;
    };
};