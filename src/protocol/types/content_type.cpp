#include "protocol/types/content_type.hpp"
#include "base/exception.hpp"

ContentType ContentTypeHelper::to_enum(const std::string &content_type_str)
{
    if (ContentTypeValues::TEXT_PLAIN == content_type_str)
    {
        return ContentType::TEXT_PLAIN;
    }
    else if (ContentTypeValues::TEXT_HTML == content_type_str)
    {
        return ContentType::TEXT_HTML;
    }
    else if (ContentTypeValues::APPLICATION_JSON == content_type_str)
    {
        return ContentType::APPLICATION_JSON;
    }
    else if (ContentTypeValues::APPLICATION_OCTET_STREAM == content_type_str)
    {
        return ContentType::APPLICATION_OCTET_STREAM;
    }
    throw InvalidParameterException("Invalid content type string: " + content_type_str);
}

std::string ContentTypeHelper::to_string(ContentType content_type)
{
    switch (content_type)
    {
    case ContentType::TEXT_PLAIN:
        return ContentTypeValues::TEXT_PLAIN;
    case ContentType::TEXT_HTML:
        return ContentTypeValues::TEXT_HTML;
    case ContentType::APPLICATION_JSON:
        return ContentTypeValues::APPLICATION_JSON;
    case ContentType::APPLICATION_OCTET_STREAM:
        return ContentTypeValues::APPLICATION_OCTET_STREAM;
    default:
        throw InvalidParameterException("Invalid content type enum value");
    }
}