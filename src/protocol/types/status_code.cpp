#include "protocol/types/status_code.hpp"

std::string http_status_code_to_string(HttpStatusCode code)
{
    switch (code)
    {
    case HttpStatusCode::OK:
        return "200 OK";
    case HttpStatusCode::CREATED:
        return "201 Created";
    case HttpStatusCode::BAD_REQUEST:
        return "400 Bad Request";
    case HttpStatusCode::NOT_FOUND:
        return "404 Not Found";
    case HttpStatusCode::INTERNAL_SERVER_ERROR:
        return "500 Internal Server Error";
    default:
        return "500 Internal Server Error";
    }
}