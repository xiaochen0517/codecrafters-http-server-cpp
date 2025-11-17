#include <iostream>
#include <boost/algorithm/string.hpp>

#include "protocol/header.hpp"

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

    std::string key = header_str.substr(0, delimiter_pos);
    std::string value = header_str.substr(delimiter_pos + 1); // Skip ": "

    std::cout << "Raw key: '" << key << "', Raw value: '" << value << "'\n";
    boost::trim(value);
    boost::trim(key);
    std::cout << "Trimmed key: '" << key << "', Trimmed value: '" << value << "'\n";

    return {key, value};
}