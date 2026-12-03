#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void) {
    int server_fd, new_socket;
    ssize_t valread;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    int opt = 1;
    char buffer[BUFFER_SIZE] = {0};
    char *buffer_response;
    const char *hello = "Hello from server";
    const char *end_session = "END";

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    memset(&address, 0, sizeof(address));
    address.sin_family =AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    valread = read(new_socket, buffer, sizeof(buffer) - 1);
    if (valread < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    buffer[valread] = '\0';
    printf("server says: client sent: %s\n", buffer);

    if (send(new_socket, hello, strlen(hello), MSG_NOSIGNAL) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
    printf("server says: Hello message sent to client\n");

    while(1){
        read(new_socket, buffer, sizeof(buffer) - 1);
        if(strcmp(buffer, end_session)){
            break;
        }
        buffer_response = strcat("client says:", buffer);
        if (send(new_socket, buffer_response, 1024, MSG_NOSIGNAL) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
        printf("server says: %s", buffer_response);
    }

    close(new_socket);
    close(server_fd);
    return 0;

}