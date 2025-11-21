#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <atomic>

#ifndef CLI11_COMPILE
#define CLI11_COMPILE
#endif
#include <CLI/CLI.hpp>

#include "protocol/http.hpp"
#include "util/str_util.hpp"
#include "server/socket_server.hpp"
#include "server/handler.hpp"
#include "server/http_router.hpp"

// 全局标志用于优雅关闭
std::atomic<bool> running(true);
std::unique_ptr<SocketServer> server;

// 信号处理函数
void signal_handler(int signal)
{
  std::cout << "\nReceived SIGINT, shutting down...\n";
  running = false;
  if (server)
  {
    server->stop();
  }
  std::cout << "Shutdown complete.\n";
  exit(0);
}

void handle_client(int client_fd, sockaddr_in client_addr, ServerConfig &config)
{
  auto last_active_time = std::chrono::steady_clock::now();
  const auto timeout_duration = std::chrono::seconds(config.keep_alive_timeout_sec);
  size_t request_count = 0;

  while (request_count < config.max_request_per_connection)
  {
    fd_set read_fds;
    FD_ZERO(&read_fds);
    FD_SET(client_fd, &read_fds);

    struct timeval tv;
    auto elapsed = std::chrono::steady_clock::now() - last_active_time;
    auto remaining = timeout_duration - elapsed;

    if (remaining <= std::chrono::seconds(0))
    {
      // 超时，关闭连接
      std::cout << "Connection timeout, closing..." << std::endl;
      break;
    }

    tv.tv_sec = std::chrono::duration_cast<std::chrono::seconds>(remaining).count();
    tv.tv_usec = 0;

    // 2. 等待数据或超时
    int ret = select(client_fd + 1, &read_fds, nullptr, nullptr, &tv);

    if (ret == 0)
    {
      // 超时
      std::cout << "Keep-alive timeout, closing..." << std::endl;
      break;
    }
    else if (ret < 0)
    {
      // 错误
      std::cerr << "select error: " << strerror(errno) << std::endl;
      break;
    }

    // 3. 有数据可读，更新活动时间
    last_active_time = std::chrono::steady_clock::now();

    // 新增请求计数
    request_count++;

    // 获取客户端请求数据
    HttpRequest request;
    try
    {
      request = HttpRequest::read_form_socket(client_fd);
    }
    catch (const std::exception &e)
    {
      std::cerr << e.what() << '\n';
      break;
    }

    HttpRequestBaseInfo base_info = request.get_base_info();

    std::cout << "<<<<<<<< Request Start <<<<<<<<\n"
              << "Method: " << HttpMethodHelper::to_string(base_info.method) << "; "
              << "Path: " << base_info.path << "; "
              << "Version: " << base_info.version << ";\n";

    for (const auto &header : request.get_headers())
    {
      std::cout << "Header: " << header.first << " => " << header.second << "\n";
    }

    std::cout << "<<<<<<<<  Request End  <<<<<<<<\n\n";

    HttpResponse response = HttpRouter::handle_request(request, config);

    // 处理客户端请求
    std::string response_str = response.build_response();

    std::cout << ">>>>>>>> Response Start >>>>>>>>\n"
              << response_str << "\n"
              << ">>>>>>>>  Response End  >>>>>>>>\n";

    send(client_fd, response_str.c_str(), response_str.size(), 0);

    std::cout << "Responsed client: " << inet_ntoa(client_addr.sin_addr) << " send " << http_status_code_to_string(response.get_status_code()) << " response\n";

    // 如果不是保持连接，关闭连接
    if (!request.get_keep_alive())
    {
      std::cout << "Connection: close received, closing connection." << std::endl;
      break;
    }
  }
  std::cout << "Closing connection to " << inet_ntoa(client_addr.sin_addr) << std::endl;
  close(client_fd);
}

void start_server(uint16_t port, size_t max_threads, std::string &directory)
{
  register_routes();
  ServerConfig config{directory};
  server = std::make_unique<SocketServer>(
      port,
      max_threads,
      config,
      ThreadPool::WaitStrategy::BLOCK // 或 REJECT、CALLER_RUNS
  );

  if (!server->start(handle_client))
  {
    std::cerr << "服务器启动失败" << std::endl;
    exit(1);
  }

  // 主线程等待
  while (running)
  {
    sleep(1);
  }
}

int main(int argc, char **argv)
{
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  CLI::App app{"A simple HTTP server"};

  // 注册信号处理器
  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  uint16_t port = 4221;
  size_t threads = 10;
  std::string directory = "";

  app.add_option("-p,--port", port, "Port to listen on")
      ->default_val("4221");
  app.add_option("-t,--threads", threads, "Number of worker threads")
      ->default_val("10");
  // --directory
  app.add_option("-d,--directory", directory, "Directory to serve files from")
      ->default_val(".");

  CLI11_PARSE(app, argc, argv);

  start_server(port, threads, directory);

  return 0;
}
