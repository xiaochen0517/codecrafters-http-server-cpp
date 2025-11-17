#include <iostream>
#include <vector>
#include <regex>
#include <sys/socket.h>
#include <boost/algorithm/string.hpp>

#include "protocol/request.hpp"

const std::regex requestLineRegex{
    R"(^(GET|POST|PUT|DELETE|HEAD|OPTIONS|PATCH|CONNECT|TRACE)\s+(.+)\s+HTTP/(\d+\.\d+)$)"};

HttpRequestBaseInfo parse_request_base_info(std::string &line_str)
{
    
}

void HttpRequest::parse_header_line(std::string &header_line)
{
    std::smatch match;
    if (std::regex_match(header_line, match, requestLineRegex))
    {
        std::cout << "Line: '" << header_line << "' Matched\n";
        parse_request_base_info(header_line);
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
        size_t crlfPos = request.find("\r\n");
        while (crlfPos != std::string::npos)
        {
            // 找到完整的一行
            std::string line = request.substr(0, crlfPos);
            // 从缓冲区移除已处理的行和 \r\n（共 +2 字节）
            request.erase(0, crlfPos + 2);
            std::cout << "Data Line: '" << line << "'\n";
            if (line.empty())
            {
                // 发现空行
                is_break = true;
                break;
            }
            http_request.parse_header_line(line);
            crlfPos = request.find("\r\n");
        }
    }
    return http_request;
}