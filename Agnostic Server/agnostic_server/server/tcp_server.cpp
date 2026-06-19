#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <thread>
#include <mutex>
#include <condition_variable>
// #include "http_common.h"
#include "http_parser.h"
#include "http_router.h"
#include "http_serializer.h"
#include "static_files.h"

using namespace std;
#define MAX_BLOCK 1
queue<int> task_queue;
mutex queue_mutex;
condition_variable cv;
vector<thread> workers;

void handle_client(int client_socket)
{
  char buffer[4096];

  int bytes_received =
      recv(
          client_socket,
          buffer,
          sizeof(buffer) - 1,
          0);

  if (bytes_received <= 0)
  {
    close(client_socket);
    return;
  }

  buffer[bytes_received] = '\0';
  HTTPRequest request =parse_http_request(buffer);
  HTTPResponse response = serve_static_file(request);
  if (response.status == HTTP_STATUS::NOT_FOUND)
  {
    response = route_request(request);
  }
  string raw_response = serialize_response(response);
  send(
      client_socket,
      raw_response.c_str(),
      raw_response.size(),
      0);

  close(client_socket);
}

void worker_thread()
{
  while (true)
  {
    unique_lock<mutex> lock(queue_mutex);
    cv.wait(lock, []()
            { return !task_queue.empty(); });
    int client_socket = task_queue.front();
    task_queue.pop();
    lock.unlock();
    handle_client(client_socket);
  }
}

int main()
{
  init_routes();
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);
  cout << bind(server_socket, (sockaddr *)(&server_address), sizeof(server_address)) << endl;
  cout << listen(server_socket, 10) << endl;
  cout << "Server listening on port 8080\n"
       << endl;
  // so that only accept is given to threads..
  for (int i = 0; i < 4; i += 1)
    workers.emplace_back(worker_thread);
  while (true)
  {
    sockaddr_in client_address;
    socklen_t client_address_size = sizeof(client_address);
    int client_socket = accept(server_socket, (sockaddr *)&client_address, &client_address_size);
    {
      cout << "Client Connected" << endl;
      {
        std::lock_guard<std::mutex> lock(queue_mutex);
        task_queue.push(client_socket);
      }
      cv.notify_one();
    }
  }
  close(server_socket);
  return 0;
}