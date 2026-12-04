#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <exception>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

constexpr const char *DESTINATION_IP_ADDRESS = "127.0.0.1";
constexpr uint16_t DESTINATION_PORT = 5000;
constexpr const char *MESSAGE_TOKEN = "token\n";

int create_socket();
void close_socket(int socket_fd);
sockaddr_in get_server_addr();
void connect_socket(int sockfd, const sockaddr *addr, socklen_t addrlen);
ssize_t sent_to_socket(int sockfd, const void *buf, size_t len, int flags);
ssize_t recv_from_socket(int sockfd, void *buf, size_t len, int flags);

int main() {
  int socket_fd{-1};
  sockaddr_in server_addr{};
  try {
    socket_fd = create_socket();
    server_addr = get_server_addr();
    connect_socket(socket_fd, reinterpret_cast<sockaddr *>(&server_addr),
                   sizeof(server_addr));
    sent_to_socket(socket_fd, MESSAGE_TOKEN, strlen(MESSAGE_TOKEN), 0);

    char socket_response[1024]{};
    recv_from_socket(socket_fd, socket_response, sizeof(socket_response), 0);
    std::cout << socket_response << "\n";
  } catch (std::exception &e) {
    if (socket_fd != -1) {
      close_socket(socket_fd);
    }
    std::cerr << e.what();
    return -1;
  }

  close_socket(socket_fd);
  return 0;
}

int create_socket() {
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == -1) {
    throw std::invalid_argument("could not create socket\n");
  }
  std::cout << "socket created: " << socket_fd << "\n";
  return socket_fd;
}

void close_socket(int socket_fd) { close(socket_fd); }

sockaddr_in get_server_addr() {
  sockaddr_in server_addr{};
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(DESTINATION_PORT);
  int res = inet_pton(AF_INET, DESTINATION_IP_ADDRESS, &server_addr.sin_addr);
  if (res != 1) {
    std::ostringstream oss;
    oss << "inet_pton fails with " << res << "\n";
    throw std::invalid_argument(oss.str());
  }
  return server_addr;
}

void connect_socket(int sockfd, const sockaddr *addr, socklen_t addrlen) {
  int res = connect(sockfd, addr, addrlen);
  if (res != 0) {
    std::ostringstream oss;
    oss << "connect failed with: " << res << " and errno: " << errno << "\n";
    throw std::invalid_argument(oss.str());
  }
  std::cout << "connection established\n";
}

ssize_t sent_to_socket(int sockfd, const void *buf, size_t len, int flags) {
  int number_of_bytes_send = send(sockfd, buf, len, flags);
  if (number_of_bytes_send == -1) {
    std::ostringstream oss;
    oss << "sent_to_socket failed with -1 and errno: " << errno << "\n";
    throw std::invalid_argument(oss.str());
  }
  return number_of_bytes_send;
}

ssize_t recv_from_socket(int sockfd, void *buf, size_t len, int flags) {
  int number_of_bytes_recv = recv(sockfd, buf, len, flags);
  if (number_of_bytes_recv == -1) {
    std::ostringstream oss;
    oss << "recv_from_socket failed with -1 and errno: " << errno << "\n";
    throw std::invalid_argument(oss.str());
  }
  return number_of_bytes_recv;
}
