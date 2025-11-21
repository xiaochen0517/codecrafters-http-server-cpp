#ifndef HTTP_REQUEST_HPP
#define HTTP_REQUEST_HPP

#include <string>
#include <unordered_map>

#include "base/exception.hpp"
#include "protocol/types/method.hpp"
#include "protocol/types/header.hpp"
#include "protocol/types/accept_encoding.hpp"

struct HttpRequestBaseInfo
{
    HttpMethod method;
    std::string path;
    std::vector<std::string> path_segments;
    std::string version;
};

class HttpRequest
{
private:
    HttpRequestBaseInfo request_base_info_;
    std::unordered_map<std::string, std::string> headers_;
    u_int64_t content_length_ = 0;
    AcceptEncoding accept_encoding_ = AcceptEncoding::NONE;
    bool keep_alive_ = false;
    std::string body_;

    void parse_header_line(std::string &header_line);

public:
    HttpRequest()
    {
    }
    ~HttpRequest()
    {
    }
    static HttpRequest read_form_socket(int socket_fd);

    const HttpRequestBaseInfo &get_base_info() const
    {
        return request_base_info_;
    }
    const std::unordered_map<std::string, std::string> &get_headers() const
    {
        return headers_;
    }
    const AcceptEncoding &get_accept_encoding() const
    {
        return accept_encoding_;
    }

    u_int64_t get_content_length() const
    {
        return content_length_;
    }
    const std::string &get_body() const
    {
        return body_;
    }
    void set_body(const std::string &body)
    {
        body_ = body;
        content_length_ = body.size();
    }

    bool get_keep_alive() const
    {
        return keep_alive_;
    }
};

#endif // HTTP_REQUEST_HPP