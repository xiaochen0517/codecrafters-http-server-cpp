#ifndef HTTP_COMMPRESS_UTIL_HPP
#define HTTP_COMMPRESS_UTIL_HPP

#include <string>

namespace CompressUtil
{
    std::string gzip_compress(const std::string &data);
} // namespace CompressUtil

#endif // HTTP_COMMPRESS_UTIL_HPP