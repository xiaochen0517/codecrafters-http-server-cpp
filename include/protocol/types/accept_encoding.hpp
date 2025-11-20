#ifndef HTTP_ACCEPT_ENCODING_HPP
#define HTTP_ACCEPT_ENCODING_HPP

#include <string>

enum class AcceptEncoding
{
    NONE,
    INENTITY,
    GZIP,
};

class AcceptEncodingHelper
{
public:
    static AcceptEncoding to_enum(const std::string &encoding_str);
    static std::string to_string(AcceptEncoding encoding);
};

#endif // HTTP_ACCEPT_ENCODING_HPP