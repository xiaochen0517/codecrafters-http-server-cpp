#ifndef HTTP_ROUTER_HPP
#define HTTP_ROUTER_HPP

#pragma once
#include <string>
#include <vector>
#include <functional>
#include <optional>

#include "server/handler.hpp"

// 处理函数类型
using HandlerFunc = std::function<HttpResponse(HttpRequest &request, ServerConfig &config)>;

// 路由条目
struct RouteEntry
{
    std::string path;
    std::string method; // GET, POST, PUT, DELETE, * 等
    HandlerFunc handler;
};

// 路由管理器
class HttpRouter
{
private:
    std::vector<RouteEntry> routes;
    static HttpRouter &instance()
    {
        static HttpRouter router;
        return router;
    }

public:
    // 注册单个路由
    static void register_route(const std::string &path,
                               const std::string &method,
                               HandlerFunc handler)
    {
        instance().routes.emplace_back(path, method, handler);
    }

    // 查找匹配的处理函数
    static std::optional<HandlerFunc> find_handler(HttpRequestBaseInfo base_info)
    {
        if (base_info.path_segments.empty())
        {
            return std::nullopt;
        }
        std::string method = HttpMethodHelper::to_string(base_info.method);
        for (const auto &route : instance().routes)
        {
            if (route.path == base_info.path_segments[0] && (route.method == "*" || route.method == method))
            {
                return route.handler;
            }
        }
        return std::nullopt;
    }

    // 处理请求
    static HttpResponse handle_request(HttpRequest &req, ServerConfig &config)
    {
        auto handler = find_handler(req.get_base_info());
        if (handler)
        {
            return handler.value()(req, config);
        }
        // 404 处理
        return HttpResponse(HttpStatusCode::NOT_FOUND, "404 Not Found");
    }

    // 获取所有路由（用于调试）
    static const std::vector<RouteEntry> &get_all_routes()
    {
        return instance().routes;
    }

    // 清空路由（用于测试）
    static void clear_routes()
    {
        instance().routes.clear();
    }
};

#endif // HTTP_ROUTER_HPP