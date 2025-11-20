#include "protocol/types/accept_encoding.hpp"
#include "util/str_util.hpp"

AcceptEncoding AcceptEncodingHelper::to_enum(const std::string &encoding_str)
{
    if (StrUtil::equals_ignore_case(encoding_str, "gzip"))
    {
        return AcceptEncoding::GZIP;
    }
    else if (StrUtil::equals_ignore_case(encoding_str, "identity"))
    {
        return AcceptEncoding::INENTITY;
    }
    return AcceptEncoding::NONE;
}

std::string AcceptEncodingHelper::to_string(AcceptEncoding encoding)
{
    switch (encoding)
    {
    case AcceptEncoding::GZIP:
        return "gzip";
    case AcceptEncoding::INENTITY:
        return "identity";
    default:
        return "";
    }
}