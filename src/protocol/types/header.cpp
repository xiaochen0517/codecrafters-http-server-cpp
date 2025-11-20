#include <iostream>

#include "protocol/types/header.hpp"
#include "util/str_util.hpp"

std::string HttpHeaders::build_http_header(const std::unordered_map<std::string, std::string> &headers)
{
    for (const auto &header_info : headers)
    {
        std::cout << header_info.first << ": " << header_info.second << "\r\n";
    }
    return "";
}

HeaderLine HttpHeaders::parse_http_header(const std::string &header_str)
{
    size_t delimiter_pos = header_str.find(":");
    if (delimiter_pos == std::string::npos)
    {
        return {"", ""};
    }

    std::string key = StrUtil::trim(header_str.substr(0, delimiter_pos));
    std::string value = StrUtil::trim(header_str.substr(delimiter_pos + 1));
    std::cout << "Trimmed key: '" << key << "', Trimmed value: '" << value << "'\n";

    return {key, value};
}