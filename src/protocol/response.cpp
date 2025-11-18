#include "protocol/response.hpp"

u_int32_t HttpResponse::get_body_length() const
{
    return body_.size();
}

std::string build_response_status_line(HttpStatusCode status_code)
{
    return "HTTP/1.1 " + http_status_code_to_string(status_code) + "\r\n";
}

std::string build_response_content_type_header(const std::string &content_type)
{
    if (content_type.empty())
    {
        return "";
    }
    return "Content-Type: " + content_type + "\r\n";
}

std::string build_response_content_length_header(const std::string &body)
{
    return (body.empty()) ? "" : ("Content-Length: " + std::to_string(body.size()) + "\r\n");
}

std::string build_response_body(const std::string &body)
{
    return "\r\n" + ((body.empty()) ? "" : body);
}

std::string HttpResponse::build_response() const
{
    return build_response_status_line(status_code_) +
           build_response_content_type_header(content_type_) +
           build_response_content_length_header(body_) +
           build_response_body(body_);
}
