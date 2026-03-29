#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

ssize_t safeRead(int fd, void *buffer, size_t bufSize) {
    ssize_t valread;
    
    do {
        valread = read(fd, buffer, bufSize);
    } while (valread < 0 && errno == EINTR);

    return valread;
}