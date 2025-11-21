#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>
#include <vector>

#include "protocol/types/method.hpp"
#include "protocol/types/status_code.hpp"
#include "protocol/types/header.hpp"
#include "protocol/types/accept_encoding.hpp"
#include "protocol/types/content_type.hpp"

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

    /**
     * 响应类型
     */
    ContentType content_type_;

    /**
     * 响应编码
     */
    AcceptEncoding content_encoding_ = AcceptEncoding::NONE;

    /**
     * 构建连接头
     */
    bool connection_close_ = false;

    /*
    响应体
    */
    std::string body_;

public:
    HttpResponse(const HttpStatusCode &status_code, const ContentType content_type, const std::string &body)
        : status_code_(status_code), content_type_(content_type), body_(body) {}
    ~HttpResponse()
    {
    }

    void set_requset(const HttpRequest &request)
    {
        content_encoding_ = request.get_accept_encoding();
        connection_close_ = !request.get_keep_alive();
    }

    /*
        自定义响应
    */
    static HttpResponse custom(const HttpRequest &requst, const HttpStatusCode status_code, const ContentType content_type, const std::string &body)
    {
        HttpResponse response(status_code, content_type, body);
        response.set_requset(requst);
        return response;
    }
    static HttpResponse custom(const HttpRequest &requst, const HttpStatusCode status_code, const std::string &body)
    {
        return custom(requst, status_code, ContentType::TEXT_PLAIN, body);
    }

    /*
        OK响应
    */
    static HttpResponse ok(const HttpRequest &requst, const ContentType content_type, const std::string &body)
    {
        HttpResponse response(HttpStatusCode::OK, content_type, body);
        response.set_requset(requst);
        return response;
    }
    static HttpResponse ok(const HttpRequest &requst, const std::string &body)
    {
        return ok(requst, ContentType::TEXT_PLAIN, body);
    }
    static HttpResponse ok(const HttpRequest &requst)
    {
        return ok(requst, ContentType::TEXT_PLAIN, "");
    }

    /*
        Not Found响应
    */
    static HttpResponse not_found(const HttpRequest &requst, const ContentType content_type, const std::string &body)
    {
        HttpResponse response(HttpStatusCode::NOT_FOUND, content_type, body);
        response.set_requset(requst);
        return response;
    }
    static HttpResponse not_found(const HttpRequest &requst, const std::string &body)
    {
        HttpResponse response(HttpStatusCode::NOT_FOUND, ContentType::TEXT_PLAIN, body);
        response.set_requset(requst);
        return response;
    }
    static HttpResponse not_found(const HttpRequest &requst)
    {
        return not_found(requst, "404 Not Found");
    }

    HttpStatusCode get_status_code() const
    {
        return status_code_;
    }

    u_int32_t get_body_length() const
    {
        return body_.size();
    }

    std::string build_response() const;
};

#endif // HTTP_RESPONSE_H