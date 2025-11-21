#include "protocol/response.hpp"
#include "util/compress_util.hpp"

std::string build_response_status_line(const HttpStatusCode status_code)
{
    return "HTTP/1.1 " + http_status_code_to_string(status_code) + "\r\n";
}

std::string build_response_content_type_header(const ContentType &content_type)
{
    std::string content_type_str = ContentTypeHelper::to_string(content_type);
    return "Content-Type: " + content_type_str + "\r\n";
}

std::string build_response_content_encoding_header(const AcceptEncoding &content_encoding)
{
    std::string encoding_str = AcceptEncodingHelper::to_string(content_encoding);
    if (encoding_str.empty())
    {
        return "";
    }
    return "Content-Encoding: " + encoding_str + "\r\n";
}

std::string build_response_connection_header(const bool &connection_close)
{
    return connection_close ? "Connection: close\r\n" : "";
}

std::string build_response_content_length_header(const std::string &body)
{
    return (body.empty()) ? "" : ("Content-Length: " + std::to_string(body.size()) + "\r\n");
}

std::string build_response_body(const std::string &body)
{
    return "\r\n" + ((body.empty()) ? "" : body);
}

std::string get_encoding_body(const AcceptEncoding &encoding, const std::string &body)
{
    switch (encoding)
    {
    case AcceptEncoding::GZIP:
        return CompressUtil::gzip_compress(body);
    default:
        return body;
    }
}

std::string HttpResponse::build_response() const
{
    std::string body = get_encoding_body(content_encoding_, body_);
    return build_response_status_line(status_code_) +
           build_response_content_type_header(content_type_) +
           build_response_content_encoding_header(content_encoding_) +
           build_response_connection_header(connection_close_) +
           build_response_content_length_header(body) +
           build_response_body(body);
}
