#ifndef HTTP_ROUTE_MACROS_HPP
#define HTTP_ROUTE_MACROS_HPP

#include "protocol/request.hpp"
#include "protocol/response.hpp"
#include "server/socket_server.hpp"
#include "server/http_router.hpp"

// 函数级注解
#define REGISTER_ROUTE(path, method, req, config, ...) \
    HttpRouter::register_route(path, method,           \
                               [](HttpRequest &req, ServerConfig &config)  __VA_ARGS__ );

#endif // HTTP_ROUTE_MACROS_HPP