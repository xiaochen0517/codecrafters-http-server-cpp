#ifndef HTTP_CONTENT_TYPE_HPP
#define HTTP_CONTENT_TYPE_HPP

#include <string>


namespace ContentTypeValues
{
    const std::string TEXT_PLAIN = "text/plain";
    const std::string TEXT_HTML = "text/html";
    const std::string APPLICATION_JSON = "application/json";
    const std::string APPLICATION_OCTET_STREAM = "application/octet-stream";
} // namespace ContentTypeValues

enum class ContentType
{
    TEXT_PLAIN,
    TEXT_HTML,
    APPLICATION_JSON,
    APPLICATION_OCTET_STREAM,
};

class ContentTypeHelper
{
public:
    static ContentType to_enum(const std::string &content_type_str);
    static std::string to_string(ContentType content_type);
};

#endif // HTTP_CONTENT_TYPE_HPP