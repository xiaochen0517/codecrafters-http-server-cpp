#ifndef HTTP_STR_UTIL_HPP
#define HTTP_STR_UTIL_HPP

#include <string>
#include <vector>

namespace StrUtil
{
    std::string trim(const std::string &str);
    std::vector<std::string> split(const std::string &str, char delimiter);
    std::vector<std::string> split(const std::string &str, const std::string &delimiter);
}

#endif // HTTP_STR_UTIL_HPP