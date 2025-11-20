#include "protocol/types/accept_encoding.hpp"
#include "util/str_util.hpp"

AcceptEncoding AcceptEncodingHelper::to_enum(const std::string &encoding_str)
{
    if (StrUtil::equals_ignore_case(encoding_str, "gzip"))
    {
        return AcceptEncoding::GZIP;
    }
    return AcceptEncoding::INENTITY;
}

std::string AcceptEncodingHelper::to_string(AcceptEncoding encoding)
{
    switch (encoding)
    {
    case AcceptEncoding::GZIP:
        return "gzip";
    default:
        return "identity";
    }
}