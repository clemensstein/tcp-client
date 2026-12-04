#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

constexpr const char *DESTINATION_IP_ADDRESS = "127.0.0.1";
constexpr uint16_t DESTINATION_PORT = 5000;
constexpr const char *MESSAGE_TOKEN = "token";
constexpr int IPV4 = AF_INET;

int create_socket();
void close_socket(int sockfd);
sockaddr_in get_server_addr();
void connect_socket(int sockfd, const sockaddr *addr, socklen_t addrlen);
ssize_t send_to_socket(int sockfd, const void *buf, size_t len, int flags);
ssize_t recv_from_socket(int sockfd, void *buf, size_t len, int flags);

int main(int argc, char *argv[]) {
  int sockfd = create_socket();
  sockaddr_in server_addr = get_server_addr();
  connect_socket(sockfd, reinterpret_cast<sockaddr *>(&server_addr),
                 sizeof(server_addr));
  int number_of_bytes_send =
      send_to_socket(sockfd, MESSAGE_TOKEN, strlen(MESSAGE_TOKEN), 0);
  char socket_respone[1024]{};
  int nubmer_of_bytes_recv =
      recv_from_socket(sockfd, socket_respone, sizeof(socket_respone), 0);
  std::cout << socket_respone << "\n";

  close_socket(sockfd);
  return 0;
}

int create_socket() {
  int sockfd = socket(IPV4, SOCK_STREAM, 0);
  return sockfd;
}

void close_socket(int sockfd) { close(sockfd); }

sockaddr_in get_server_addr() {
  sockaddr_in server_addr{};
  server_addr.sin_family = IPV4;
  server_addr.sin_port = htons(DESTINATION_PORT);
  int result = inet_pton(IPV4, DESTINATION_IP_ADDRESS, &server_addr.sin_addr);
  return server_addr;
}

void connect_socket(int sockfd, const sockaddr *addr, socklen_t addrlen) {
  int result = connect(sockfd, addr, addrlen);
}

ssize_t send_to_socket(int sockfd, const void *buf, size_t len, int flags) {
  int number_of_bytes_send = send(sockfd, buf, len, flags);
  return number_of_bytes_send;
}

ssize_t recv_from_socket(int sockfd, void *buf, size_t len, int flags) {
  int number_of_bytes_read = recv(sockfd, buf, len, flags);
  return number_of_bytes_read;
}
