#include <iostream>
#include <vector>
#include <regex>
#include <tuple>
#include <sys/socket.h>

#include "protocol/request.hpp"
#include "protocol/types/header.hpp"
#include "util/str_util.hpp"
#include "util/path_util.hpp"

const std::regex requestLineRegex{
    R"(^(GET|POST|PUT|DELETE|HEAD|OPTIONS|PATCH|CONNECT|TRACE)\s+(.+)\s+HTTP/(\d+\.\d+)$)"};

HttpRequestBaseInfo parse_request_base_info(std::string &line_str)
{
    std::vector<std::string> components = StrUtil::split(line_str, " ");
    if (components.size() != 3)
    {
        throw InvalidParameterException("Invalid HTTP request line: " + line_str);
    }
    if (components[2] != "HTTP/1.1")
    {
        throw InvalidParameterException("Unsupported HTTP version: " + components[2]);
    }
    std::vector<std::string> path_segments = PathUtil::split_url_path(components[1]);
    return HttpRequestBaseInfo{
        HttpMethodHelper::to_enum(components[0]),
        components[1],
        path_segments,
        components[2]};
}

std::tuple<std::string, std::string> parse_request_header(std::string &line_str)
{
    size_t pos = line_str.find(": ");
    if (pos == std::string::npos)
    {
        throw InvalidParameterException("Invalid HTTP header line: " + line_str);
    }

    std::string key = line_str.substr(0, pos);
    std::string value = line_str.substr(pos + 2);

    return {key, value};
}

AcceptEncoding parse_accept_encoding(const std::string &header_value)
{
    // 使用逗号分隔符拆分编码列表
    std::vector<std::string> encodings = StrUtil::split(header_value, ",");
    for (const auto &encoding : encodings)
    {
        std::string trimmed_encoding = StrUtil::trim(encoding);
        if (trimmed_encoding.empty())
        {
            continue;
        }
        AcceptEncoding encoding_enum = AcceptEncodingHelper::to_enum(trimmed_encoding);
        if (encoding_enum != AcceptEncoding::NONE)
        {
            return encoding_enum;
        }
    }
    return AcceptEncoding::NONE;
}

void HttpRequest::parse_header_line(std::string &header_line)
{
    std::smatch match;
    if (std::regex_match(header_line, match, requestLineRegex))
    {
        request_base_info_ = parse_request_base_info(header_line);
    }
    else
    {
        auto [header_key, header_value] = parse_request_header(header_line);
        headers_.insert({header_key, header_value});
        if (StrUtil::equals_ignore_case(header_key, std::string(HttpHeaders::CONTENT_LENGTH)))
        {
            content_length_ = std::stoull(header_value);
        }
        else if (StrUtil::equals_ignore_case(header_key, std::string(HttpHeaders::ACCEPT_ENCODING)))
        {
            accept_encoding_ = parse_accept_encoding(header_value);
        }
        else if (StrUtil::equals_ignore_case(header_key, std::string(HttpHeaders::CONNECTION)))
        {
            keep_alive_ = !StrUtil::equals_ignore_case(header_value, "close");
        }
    }
}

HttpRequest HttpRequest::read_form_socket(int socket_fd)
{
    HttpRequest http_request;

    bool is_break = false;
    std::string request;
    const int CHUNK_SIZE = 2048;
    char buffer[CHUNK_SIZE];

    ssize_t bytesRead;
    while (!is_break && (bytesRead = recv(socket_fd, buffer, CHUNK_SIZE, 0)) > 0)
    {
        request.append(buffer, bytesRead);
        // 遍历当前已获取到的数据，以行为单位读取请求头并进行处理
        size_t crlfPos = request.find("\r\n");
        while (crlfPos != std::string::npos)
        {
            // 找到完整的一行
            std::string line = request.substr(0, crlfPos);
            // 从缓冲区移除已处理的行和 \r\n（共 +2 字节）
            request.erase(0, crlfPos + 2);
            if (line.empty())
            {
                // 发现空行，表示请求头结束
                is_break = true;
                break;
            }
            http_request.parse_header_line(line);
            // 查找下一行的 \r\n
            crlfPos = request.find("\r\n");
        }
    }
    // 检查是否正常读取到了请求信息
    if (http_request.get_base_info().version != "HTTP/1.1")
    {
        throw InvalidParameterException("Failed to read HTTP request from socket");
    }
    // 截取 content_length_ 长度的内容作为请求体
    if (http_request.content_length_ > 0 && request.size() >= http_request.content_length_)
    {
        http_request.body_ = request.substr(0, http_request.content_length_);
    }
    return http_request;
}