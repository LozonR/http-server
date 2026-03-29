#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include "Includes/functions.h"

#define PORT 8080

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int status, client_fd;
    struct sockaddr_in server_addr;
    ssize_t valread;
    char buffer[1024];

    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family  = AF_INET;
    server_addr.sin_port    = htons(PORT);

    // IPv4: text -> binary
    if (inet_pton(AF_INET, "192.168.1.29", &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    if ((status = connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr))) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    send(client_fd, argv[1], strlen(argv[1]), 0);

    valread = safeRead(client_fd, buffer, sizeof(buffer) - 1);
    if (valread < 0) {
        perror("Read error");
        close(client_fd);
        exit(EXIT_FAILURE);
    }
    if (valread == 0) {
        fprintf(stderr, "Server closed connection\n");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    buffer[valread] = '\0';
    printf("Recieved: %s\n", buffer);

    close(client_fd);
    exit(EXIT_SUCCESS);
}