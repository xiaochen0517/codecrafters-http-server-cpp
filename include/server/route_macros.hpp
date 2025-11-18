#ifndef HTTP_ROUTE_MACROS_HPP
#define HTTP_ROUTE_MACROS_HPP

#include "protocol/request.hpp"
#include "protocol/response.hpp"
#include "server/socket_server.hpp"
#include "server/http_router.hpp"

// 函数级注解
#define ROUTE(path_str, method_str)          \
    static struct _RouteRegistrar_##__LINE__ \
    {                                        \
        _RouteRegistrar_##__LINE__();        \
    } _route_registrar_##__LINE__;           \
    _RouteRegistrar_##__LINE__::_RouteRegistrar_##__LINE__()

#define HTTP_GET(path_str) \
    HTTP_METHOD(path_str, "GET")

#define HTTP_POST(path_str) \
    HTTP_METHOD(path_str, "POST")

#define HTTP_PUT(path_str) \
    HTTP_METHOD(path_str, "PUT")

#define HTTP_DELETE(path_str) \
    HTTP_METHOD(path_str, "DELETE")

#define HTTP_METHOD(path_str, method_str)                                                                                                                                                           \
private:                                                                                                                                                                                            \
    static bool _register_route_##__LINE__()                                                                                                                                                        \
    {                                                                                                                                                                                               \
        HttpRouter::register_route(path_str, method_str, [](HttpRequest &req, ServerConfig &config) { return std::make_unique<std::decay_t<decltype(*this)>>()->handle_##__LINE__(req, config); }); \
        return true;                                                                                                                                                                                \
    }                                                                                                                                                                                               \
    static bool _route_registered_##__LINE__;                                                                                                                                                       \
                                                                                                                                                                                                    \
public:                                                                                                                                                                                             \
    HttpResponse handle_##__LINE__(HttpRequest &req, ServerConfig &config)

#endif // HTTP_ROUTE_MACROS_HPP