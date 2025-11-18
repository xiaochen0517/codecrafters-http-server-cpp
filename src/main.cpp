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
#include <CLI/CLI.hpp>

#include "protocol/http.hpp"
#include "util/str_util.hpp"
#include "server/socket_server.hpp"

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

void handle_client(int client_fd, sockaddr_in client_addr)
{
  while (true)
  {
    // 获取客户端请求数据
    HttpRequest request = HttpRequest::read_form_socket(client_fd);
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

    HttpResponse response(HttpStatusCode::NOT_FOUND, "");

    if (base_info.path_segments.empty())
    {
      response = HttpResponse(HttpStatusCode::OK, "Welcome to my HTTP server!");
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "hello"))
    {
      response = HttpResponse(HttpStatusCode::OK, "text/plain", "Hello, World!");
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "echo"))
    {
      if (base_info.path_segments.size() != 2)
      {
        response = HttpResponse(HttpStatusCode::NOT_FOUND, "Path for echo must be /echo/{message}");
      }
      else
      {
        response = HttpResponse(HttpStatusCode::OK, base_info.path_segments[1]);
      }
    }
    else if (StrUtil::equals_ignore_case(base_info.path_segments[0], "user-agent"))
    {
      auto headers = request.get_headers();
      if (headers.find("User-Agent") != headers.end())
      {
        response = HttpResponse(HttpStatusCode::OK, headers["User-Agent"]);
      }
      else
      {
        response = HttpResponse(HttpStatusCode::OK, "No User-Agent header found");
      }
    }

    // 处理客户端请求
    std::string response_str = response.build_response();

    std::cout << ">>>>>>>> Response Start >>>>>>>>\n"
              << response_str << "\n"
              << ">>>>>>>>  Response End  >>>>>>>>\n";

    send(client_fd, response_str.c_str(), response_str.size(), 0);

    std::cout << "Client connected: " << inet_ntoa(client_addr.sin_addr) << " send " << http_status_code_to_string(response.get_status_code()) << " response\n";

    close(client_fd);
    break; // HTTP 短连接
  }
}

void start_server(uint16_t port, size_t max_threads)
{

  server = std::make_unique<SocketServer>(
      port,
      max_threads,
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

  app.add_option("-p,--port", port, "Port to listen on")
      ->default_val("4221");
  app.add_option("-t,--threads", threads, "Number of worker threads")
      ->default_val("10");

  CLI11_PARSE(app, argc, argv);

  start_server(port, threads);

  return 0;
}
