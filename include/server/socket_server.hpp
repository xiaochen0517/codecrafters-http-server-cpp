#ifndef HTTP_SOCKET_SERVER_HPP
#define HTTP_SOCKET_SERVER_HPP

#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <iostream>
#include <atomic>

#include "util/thread_pool.hpp"

struct ServerConfig
{
    std::string directory;
    uint32_t connect_timeout_sec = 5;
    uint32_t keep_alive_timeout_sec = 10;
    uint32_t max_request_per_connection = 100;
};

class SocketServer
{
public:
    using ConnectionHandler = std::function<void(int client_fd, sockaddr_in client_addr, ServerConfig &config)>;

    SocketServer(uint16_t port,
                 size_t max_threads,
                 ServerConfig config,
                 ThreadPool::WaitStrategy strategy = ThreadPool::WaitStrategy::BLOCK)
        : port_(port), config_(config), thread_pool_(max_threads, max_threads * 2, strategy), running_(false), server_fd_(-1) {}

    ~SocketServer()
    {
        stop();
    }

    bool start(ConnectionHandler handler)
    {
        handler_ = std::move(handler);

        // 创建 socket
        server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd_ < 0)
        {
            std::cerr << "创建 socket 失败: " << strerror(errno) << std::endl;
            return false;
        }

        // 设置 SO_REUSEADDR
        int opt = 1;
        if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        {
            std::cerr << "setsockopt 设置地址复用失败: " << strerror(errno) << std::endl;
            close(server_fd_);
            return false;
        }
        // 设置接收超时 SO_RCVTIMEO
        struct timeval tv;
        tv.tv_sec = 30;
        tv.tv_usec = 0; 
        if (setsockopt(server_fd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
        {
            std::cerr << "setsockopt 设置接收超时失败: " << strerror(errno) << std::endl;
            close(server_fd_);
            return false;
        }

        // 绑定地址
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port_);

        if (bind(server_fd_, (sockaddr *)&address, sizeof(address)) < 0)
        {
            std::cerr << "绑定失败: " << strerror(errno) << std::endl;
            close(server_fd_);
            return false;
        }

        // 监听
        if (listen(server_fd_, SOMAXCONN) < 0)
        {
            std::cerr << "监听失败: " << strerror(errno) << std::endl;
            close(server_fd_);
            return false;
        }

        running_ = true;

        // 创建接受连接的线程
        pthread_create(&accept_thread_, nullptr, accept_loop, this);

        std::cout << "服务器启动在端口 " << port_ << std::endl;
        return true;
    }

    void stop()
    {
        if (!running_)
            return;

        running_ = false;

        // 关闭服务器 socket 以中断 accept
        if (server_fd_ >= 0)
        {
            shutdown(server_fd_, SHUT_RDWR);
            close(server_fd_);
            server_fd_ = -1;
            std::cout << "服务器正在关闭..." << std::endl;
        }

        pthread_join(accept_thread_, nullptr);
        thread_pool_.shutdown();

        std::cout << "服务器已停止" << std::endl;
    }

    size_t active_connections() const
    {
        return thread_pool_.active_threads();
    }

private:
    static void *accept_loop(void *arg)
    {
        auto *server = static_cast<SocketServer *>(arg);
        server->accept_connections();
        return nullptr;
    }

    void accept_connections()
    {
        while (running_)
        {
            sockaddr_in client_addr{};
            socklen_t addr_len = sizeof(client_addr);

            int client_fd = accept(server_fd_, (sockaddr *)&client_addr, &addr_len);

            if (client_fd < 0)
            {
                if (running_)
                {
                    std::cerr << "接受连接失败: " << strerror(errno) << std::endl;
                }
                continue;
            }

            // 提交到线程池处理
            bool submitted = thread_pool_.submit([this, client_fd, client_addr]()
                                                 { handle_connection(client_fd, client_addr); });

            if (!submitted)
            {
                std::cerr << "线程池已满，拒绝连接" << std::endl;
                close(client_fd);
            }
        }
    }

    void handle_connection(int client_fd, sockaddr_in client_addr)
    {
        std::cout << "新连接来自 "
                  << inet_ntoa(client_addr.sin_addr)
                  << ":" << ntohs(client_addr.sin_port)
                  << " [活跃连接: " << active_connections() << "]"
                  << std::endl;

        // 调用用户定义的处理函数
        if (handler_)
        {
            handler_(client_fd, client_addr, config_);
        }

        close(client_fd);

        std::cout << "连接关闭 "
                  << inet_ntoa(client_addr.sin_addr)
                  << ":" << ntohs(client_addr.sin_port)
                  << std::endl;
    }

    uint16_t port_;
    ServerConfig config_;
    ThreadPool thread_pool_;
    ConnectionHandler handler_;
    std::atomic<bool> running_;
    int server_fd_;
    pthread_t accept_thread_;
};

#endif // HTTP_SOCKET_SERVER_HPP