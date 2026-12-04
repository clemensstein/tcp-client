man 2 socket
man 2 connect
man 2 send
man 2 recv
man 3 htons
man 3 inet_pton

#include <arpa/inet.h>
#include <cerrno>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

constexpr const char *DESTINATION_IP_ADRESS = "";
constexpr uint16_t DESTINATION_PORT = ;
constexpr const char *MESSAGE_TOKEN = "";

int create_socket();

void close_socket(int sockfd) {
    close(sockfd);
};

socketaddr_in get_server_addr(){
    sockaddr_in server_addr{};
    server_addr.sin_familiy = AF_INET;
    server_addr.sin_port = htons(DESTINATION_PORT);
    int res = inet_pton(AF_INET, 
                        DESTINATION_IP_ADRESS, 
                        &server_addr.sin_addr
    );
};

void connect_socket(
    int sockfd, 
    const sockadd *addr, 
    socklen_t addrlen
);

ssize_t sent_to_socket(
    int sockfd, 
    const void *buf, 
    size_t len, 
    int flags
);

ssize_t recv_from_socket(
    int sockfd, 
    void *buf, 
    size_t len, 
    int flags
);

htons(uint16_t)
converts 16 Bit int to Network Byte Order (Big Endian)

inet_pton(
    AF_INET, 
    DESTINATION_IP_ADRESS, 
    &server_addr.sin_addr
);
converts ip from string to hex presentationand saves it to destination pointer
