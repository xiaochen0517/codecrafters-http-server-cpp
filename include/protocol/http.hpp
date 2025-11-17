#ifndef HTTP_H
#define HTTP_H

#include <string>
#include <vector>

#include "protocol/method.hpp"
#include "protocol/status_code.hpp"
#include "protocol/header.hpp"

#include "protocol/request.hpp"

/*
HTTP响应类
*/
class HttpResponse
{
private:
    /*
    状态码
    */
    HttpStatusCode status_code_;

    /*
    响应头列表
    */
    std::vector<std::string> headers_;

    /*
    响应体
    */
    std::string body_;

public:
    HttpResponse(HttpStatusCode status_code, const std::string &body)
        : status_code_(status_code), body_(body) {}
    ~HttpResponse()
    {}

    HttpStatusCode get_status_code() const
    {
        return status_code_;
    }

    u_int32_t get_body_length() const;

    std::string build_response() const;
};

#endif // HTTP_H