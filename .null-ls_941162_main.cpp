#include <arpa/inet.h>
#include <exception>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <sys/socket.h>
#include <unistd.h>

constexpr char *DESTINATION_IP_ADDRESS = "127.0.0.1";

int create_socket();
void close_socket(int socket_fd);
sockaddr_in setup_connect();

int main() {
  int socket_fd{};
  sockaddr_in serverAddr{};
  try {
    socket_fd = create_socket();
    serverAddr = setup_connect();
  } catch (std::exception &e) {
    std::cerr << e.what();
    return -1;
  }

  close_socket(socket_fd);
  return 0;
}

int create_socket() {
  // Adress family internet
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == -1) {
    std::cerr << "socket not created\n";
    return -1;
  }
  std::cout << "socket created: " << socket_fd << "\n";
  return socket_fd;
}

void close_socket(int socket_fd) { close(socket_fd); }

sockaddr_in setup_connect() {
  sockaddr_in serverAddr{};
  serverAddr.sin_family = AF_INET;
  // host to network
  serverAddr.sin_port = htons(5000);
  int res = inet_pton(AF_INET, DESTINATION_IP_ADDRESS, &serverAddr.sin_addr);
  if (res != 1) {
    std::stringstream iss;
    iss << "inet_pton fails with " << res << "\n";
    throw std::invalid_argument(iss.str());
  }
  return serverAddr;
};
