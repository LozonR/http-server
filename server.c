#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include "Includes/functions.h"

#define PORT 8080

/*----------------------------------------------------------------------*
 |  struct sockaddr_in {                                                |
 |      sa_family_t     sin_family; // address family: AF_INET          |
 |      in_port_t       sin_port;   // port in network byte order       |
 |      struct in_addr  sin_addr;   // internet address                 |
 |  }                                                                   |
 |                                                                      |
 |  struct in_addr {                                                    |
 |      uint32_t        s_addr;     // address in network byte order    |
 |  }                                                                   |
-*----------------------------------------------------------------------*/

void getIPv4(int, char*);
int handleClient(int client_fd);
ssize_t handleRequest(char *, char *, size_t);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addr_size = sizeof(address);
    bool flag = true;
    /*---------------------------------------*
    | Outline:                               |
    |      create socket fd for server       |
    |      set socket options                |
    |      attach socket to port w/ bind()   |
    |      listen w/ listen()                |
    |      accept() connection               |
    -*---------------------------------------*/
    
    // create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Failed to set SO_REUSEADDR");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // set address fields
    address.sin_family         = AF_INET;
    address.sin_port           = htons(PORT);
    address.sin_addr.s_addr    = INADDR_ANY;
    
    // bind port
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Failed to bind to port");
        exit(EXIT_FAILURE);
    }
    
    // listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("Failed to listen");
        exit(EXIT_FAILURE);
    }
    
    while (flag) {
        // accept connection
        while ((new_socket = accept(server_fd, (struct sockaddr*)&address, &addr_size)) < 0);

        pid_t pid = fork();
        if (pid < 0) {
            perror("Failed to fork");
            close(new_socket);
            continue;
        }

        if (pid == 0) {
            close(server_fd);
            handleClient(new_socket);
            close(new_socket);
            exit(EXIT_SUCCESS);
        }

        close(new_socket);
        int status;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid failed");
            continue;
        }
    }

    close(server_fd);
    exit(EXIT_SUCCESS);
}

int handleClient(int client_fd) {
    // get the client's IP address for logging
    char ipBuf[50];
    getIPv4(client_fd, ipBuf);
    printf("Connected by %s\n", ipBuf);

    // read incoming data from the client
    char buffer[1024*512];
    ssize_t valread = safeRead(client_fd, buffer, sizeof(buffer) - 1);
    if (valread < 0) {
        perror("Read error");
        return 0;
    }
    if (valread == 0) {
        printf("Client closed connection\n");
        return 0;
    }

    // null-terminate and display the received message
    buffer[valread] = '\0';
    printf("%s\n", buffer);

    char response[1024*1024];
    handleRequest(buffer, response, sizeof(response));

    send(client_fd, response, strlen(response), 0);
    return 0;
}

ssize_t handleRequest(char *request, char* response, size_t nsize) {
    char response_header[] = "HTTP/1.1 200 OK\n\n";
    char contents[1024*512];
    int index_html_fd = open("Website/index.html", O_RDONLY);
    ssize_t valread = read(index_html_fd, contents, sizeof(contents) - 1);
    if (valread < 0) {
        perror("read error");
    }
    if (valread == 0) {
        printf("EOF reached");
    }
    close(index_html_fd);

    contents[valread] = '\0';
    snprintf(response, nsize, "%s%s", response_header, contents);
    printf("\n%s\n", response);
    return strlen(response);
}

void getIPv4(int socket_fd, char *ipBuf) {
    struct sockaddr_in addr;
    socklen_t addr_size = sizeof(addr);
    getpeername(socket_fd, (struct sockaddr*)&addr, &addr_size);
    strcpy(ipBuf, inet_ntoa(addr.sin_addr));
}