#ifndef HTTP_METHOD_HPP
#define HTTP_METHOD_HPP

#include <string>

#include "base/exception.hpp"

enum class HttpMethod
{
    GET,
    POST,
    PUT,
    DELETE,
    HEAD,
    OPTIONS,
    PATCH,
    CONNECT,
    TRACE
};

namespace HttpMethodHelper
{
    inline std::string to_string(HttpMethod method)
    {
        switch (method)
        {
        case HttpMethod::GET:
            return "GET";
        case HttpMethod::POST:
            return "POST";
        case HttpMethod::PUT:
            return "PUT";
        case HttpMethod::DELETE:
            return "DELETE";
        case HttpMethod::HEAD:
            return "HEAD";
        case HttpMethod::OPTIONS:
            return "OPTIONS";
        case HttpMethod::PATCH:
            return "PATCH";
        case HttpMethod::CONNECT:
            return "CONNECT";
        case HttpMethod::TRACE:
            return "TRACE";
        default:
            throw InvalidParameterException("Can't convert unknown method to string.");
        }
    }
    inline HttpMethod to_enum(std::string &method)
    {
        if ("GET" == method)
        {
            return HttpMethod::GET;
        }
        else if ("POST" == method)
        {
            return HttpMethod::POST;
        }
        else if ("PUT" == method)
        {
            return HttpMethod::PUT;
        }
        else if ("DELETE" == method)
        {
            return HttpMethod::DELETE;
        }
        else if ("HEAD" == method)
        {
            return HttpMethod::HEAD;
        }
        else if ("OPTIONS" == method)
        {
            return HttpMethod::OPTIONS;
        }
        else if ("PATCH" == method)
        {
            return HttpMethod::PATCH;
        }
        else if ("CONNECT" == method)
        {
            return HttpMethod::CONNECT;
        }
        else if ("TRACE" == method)
        {
            return HttpMethod::TRACE;
        }
        else
        {
            throw InvalidParameterException("Can't convert unknown method to enum.");
        }
    }
}

#endif // HTTP_METHOD_HPP