/*----------------------------------------------------------------------------------*
 | Author:     Riley Lozon                                                          |
 | Created:    2026-03-27                                                           |
 |                                                                                  |
 | MIT License                                                                      |
 |                                                                                  |
 | Copyright (c) 2026 Riley Lozon                                                   |
 |                                                                                  |
 | Permission is hereby granted, free of charge, to any person obtaining a copy     |
 | of this software and associated documentation files (the "Software"), to deal    |
 | in the Software without restriction, including without limitation the rights     |
 | to use, copy, modify, merge, publish, distribute, sublicense, and/or sell        |
 | copies of the Software, and to permit persons to whom the Software is            |
 | furnished to do so, subject to the following conditions:                         |
 |                                                                                  |
 | The above copyright notice and this permission notice shall be included in all   |
 | copies or substantial portions of the Software.                                  |
 |                                                                                  |
 | THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR       |
 | IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,         |
 | FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE      |
 | AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER           |
 | LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,    |
 | OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE    |
 | SOFTWARE.                                                                        |
-*----------------------------------------------------------------------------------*/

#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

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

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addr_size = sizeof(address);
    _Bool flag = true;
    /*---------------------------------------*
    | Outline:                              |
    |      create socket fd for server      |
    |      attach socket to port w/ bind()  |
    |      listen w/ listen()               |
    |      accept() connection              |
    -*---------------------------------------*/
    
    // create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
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
        
        // get client ip
        char ipBuf[50];
        getIPv4(new_socket, ipBuf);
        printf("Connected by %s\n", ipBuf);
        
        ssize_t valread;
        char buffer[1024];
        if ((valread = read(new_socket, buffer, sizeof(buffer) - 1)) < 0) {
            perror("Read error");
            exit(EXIT_FAILURE);
        }
        buffer[valread] = '\0';

        printf("Read %s\n", buffer);
        if (strcmp(buffer, "stop") == 0) {
            flag = false;
            send(new_socket, "Server shutdown!", 16, 0);
            break;
        }

        send(new_socket, buffer, strlen(buffer), 0);

        close(new_socket);
    }

    close(server_fd);
    exit(EXIT_SUCCESS);
}

void getIPv4(int socket_fd, char *ipBuf) {
    struct sockaddr_in addr;
    socklen_t addr_size = sizeof(addr);
    int res = getpeername(socket_fd, (struct sockaddr*)&addr, &addr_size);
    strcpy(ipBuf, inet_ntoa(addr.sin_addr));
}