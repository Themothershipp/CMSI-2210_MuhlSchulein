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

int main(void)
{
    int sock;
    ssize_t valread;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    char input[1024];
    const char *hello = "Hello from client";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    /* inet_pton() returns 0 for a bad string and does not set errno */
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "invalid address or address not supported\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    /* MSG_NOSIGNAL: return an error instead of dying from SIGPIPE */
    if (send(sock, hello, strlen(hello), MSG_NOSIGNAL) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
    printf("   client says: Hello message sent from client\n");

    /* Leave one byte free so the string stays null-terminated */
    valread = read(sock, buffer, sizeof(buffer) - 1);
    if (valread < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    buffer[valread] = '\0';
    printf("   client says: server sent: %s\n", buffer);


    while(1){
        if(read(sock, buffer, sizeof(buffer) - 1) < 0){
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        printf("server says: %s", buffer);
        fgets(input, sizeof(input), stdin);
        if (send(sock, input, strlen(input), MSG_NOSIGNAL) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
        if(strcmp(input, "END")) {
            break;
        }
    }

    close(sock);
    return 0;
}