#ifndef HTTP_STR_UTIL_HPP
#define HTTP_STR_UTIL_HPP

#include <string>
#include <vector>

namespace StrUtil
{
    std::string trim(const std::string &str);
    std::vector<std::string> split(const std::string &str, char delimiter);
    std::vector<std::string> split(const std::string &str, const std::string &delimiter);

    bool starts_with(const std::string &str, const std::string &prefix);
    bool equals_ignore_case(const std::string &a, const std::string &b);
}

#endif // HTTP_STR_UTIL_HPP