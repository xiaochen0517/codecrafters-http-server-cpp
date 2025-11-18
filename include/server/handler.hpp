#ifndef HTTP_HANDLER_HPP
#define HTTP_HANDLER_HPP

#pragma once
#include <sys/socket.h>
#include <arpa/inet.h>

#include "protocol/response.hpp"
#include "server/socket_server.hpp"

void register_routes();

class DefaultHandler
{
public:
    static HttpResponse handle(HttpRequest &request, ServerConfig &config);
};

#endif // HTTP_HANDLER_HPP