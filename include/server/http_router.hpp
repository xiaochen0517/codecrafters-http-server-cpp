#ifndef HTTP_ROUTER_HPP
#define HTTP_ROUTER_HPP

#pragma once
#include <string>
#include <vector>
#include <functional>
#include <optional>

#include "server/handler.hpp"
#include "util/path_util.hpp"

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
            return [](HttpRequest &req, ServerConfig &config) {
                return HttpResponse(HttpStatusCode::OK, "Welcome to the HTTP Server!");
            };
        }
        std::string method = HttpMethodHelper::to_string(base_info.method);
        for (const auto &route : instance().routes)
        {
            std::vector<std::string> route_path_segments = PathUtil::split_url_path(route.path);
            // 判断当前路由的所有n个段是否与请求路径的前n个段匹配
            if (route_path_segments.size() > base_info.path_segments.size())
            {
                continue; // 路由路径段多于请求路径段，必不匹配
            }
            bool all_segments_match = true;
            for (size_t i = 0; i < route_path_segments.size(); ++i)
            {
                bool segment_match = StrUtil::equals_ignore_case(route_path_segments[i], base_info.path_segments[i]);
                if (!segment_match)
                {
                    all_segments_match = false;
                    break;
                }
            }
            if (all_segments_match && (route.method == "*" || route.method == method))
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