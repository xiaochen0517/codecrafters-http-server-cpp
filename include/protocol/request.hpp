#ifndef HTTP_REQUEST_HPP
#define HTTP_REQUEST_HPP

#include <string>
#include <unordered_map>

#include "base/exception.hpp"
#include "protocol/method.hpp"
#include "protocol/header.hpp"

struct HttpRequestBaseInfo
{
    HttpMethod method_;
    std::string path_;
    std::string protocol_version_;
};

class HttpRequest
{
private:
    HttpRequestBaseInfo request_base_info_;
    std::unordered_map<std::string, std::string> headers_;
    u_int64_t content_length_ = 0;

    void parse_header_line(std::string &header_line);

public:
    HttpRequest()
    {
    }
    ~HttpRequest()
    {
    }
    static HttpRequest read_form_socket(int socket_fd);
};

#endif // HTTP_REQUEST_HPP