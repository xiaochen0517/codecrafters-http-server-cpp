#ifndef HTTP_HEADER_HPP
#define HTTP_HEADER_HPP

#include <string>
#include <string_view>
#include <unordered_map>

struct HeaderLine
{
    std::string key;
    std::string value;
};

struct HttpHeaders
{
    static constexpr std::string_view END_RN = "\r\n\r\n";

    static constexpr std::string_view CONTENT_LENGTH = "Content-Length";
    static constexpr std::string_view CONNECTION = "Connection";
    static constexpr std::string_view HOST = "Host";
    static constexpr std::string_view USER_AGENT = "User-Agent";
    static constexpr std::string_view ACCEPT = "Accept";
    static constexpr std::string_view ACCEPT_ENCODING = "Accept-Encoding";
    static constexpr std::string_view ACCEPT_LANGUAGE = "Accept-Language";

    static std::string build_http_header(const std::unordered_map<std::string, std::string> &headers);

    static HeaderLine parse_http_header(const std::string &header_str);
};

#endif // HTTP_HEADER_HPP