#ifndef HTTP_STATUS_CODE_HPP
#define HTTP_STATUS_CODE_HPP

#include <string>

enum class HttpStatusCode
{
    OK = 200,
    CREATED = 201,
    BAD_REQUEST = 400,
    NOT_FOUND = 404,
    INTERNAL_SERVER_ERROR = 500
};

std::string http_status_code_to_string(HttpStatusCode code);

#endif // HTTP_STATUS_CODE_HPP