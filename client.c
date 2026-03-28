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

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char **argv) {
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

    if ((valread = read(client_fd, buffer, sizeof(buffer) - 1)) < 0) {
        perror("Read error");
        exit(EXIT_FAILURE);
    }

    printf("Recieved: %s\n", buffer);

    close(client_fd);
    exit(EXIT_SUCCESS);
}