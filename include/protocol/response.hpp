#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>
#include <vector>

#include "protocol/method.hpp"
#include "protocol/status_code.hpp"
#include "protocol/header.hpp"

#include "protocol/request.hpp"

namespace HttpResponseContentType
{
    const std::string TEXT_PLAIN = "text/plain";
    const std::string TEXT_HTML = "text/html";
    const std::string APPLICATION_JSON = "application/json";
    const std::string APPLICATION_OCTET_STREAM = "application/octet-stream";
} // namespace HttpResponseContentType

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

    /**
     * 响应类型
     */
    std::string content_type_;

    /*
    响应体
    */
    std::string body_;

public:
    HttpResponse(HttpStatusCode status_code, const std::string content_type, const std::string &body)
        : status_code_(status_code), content_type_(content_type), body_(body) {}
    HttpResponse(HttpStatusCode status_code, const std::string &body)
        : HttpResponse(status_code, HttpResponseContentType::TEXT_PLAIN, body) {}
    ~HttpResponse()
    {
    }

    HttpStatusCode get_status_code() const
    {
        return status_code_;
    }

    u_int32_t get_body_length() const;

    std::string build_response() const;
};

#endif // HTTP_RESPONSE_H