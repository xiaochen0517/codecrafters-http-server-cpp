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

#include "protocol/http.hpp"

// 全局标志用于优雅关闭
std::atomic<bool> running(true);
int server_fd_global = -1;

// 信号处理函数
void signal_handler(int signal)
{
  if (signal == SIGINT)
  {
    std::cout << "\nReceived SIGINT, shutting down...\n";
    running = false;
    if (server_fd_global >= 0)
    {
      close(server_fd_global);
    }
    exit(0);
  }
}

int main(int argc, char **argv)
{
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // 注册信号处理器
  signal(SIGINT, signal_handler);

  // You can use print statements as follows for debugging, they'll be visible when running tests.
  std::cout << "Logs from your program will appear here!\n";

  // TODO: Uncomment the code below to pass the first stage

  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0)
  {
    std::cerr << "Failed to create server socket\n";
    return 1;
  }

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
  {
    std::cerr << "setsockopt failed\n";
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(4221);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0)
  {
    std::cerr << "Failed to bind to port 4221\n";
    return 1;
  }

  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0)
  {
    std::cerr << "listen failed\n";
    return 1;
  }

  struct sockaddr_in client_addr;
  int client_addr_len = sizeof(client_addr);

  std::cout << "Waiting for a client to connect...\n";

  while (1)
  {
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_len);
    if (client_fd < 0)
    {
      std::cerr << "accept failed\n";
      continue;
    }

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
    else if (base_info.path_segments[0] == "hello")
    {
      response = HttpResponse(HttpStatusCode::OK, "text/plain", "Hello, World!");
    }
    else if (base_info.path_segments[0] == "echo")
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
    else if (base_info.path_segments[0] == "user-agent")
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
  }
  close(server_fd);

  return 0;
}
