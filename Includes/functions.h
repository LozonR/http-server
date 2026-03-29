#ifndef FUNCTIONS_H
    #define FUNCTIONS_H

    #include <unistd.h>

    ssize_t safeRead(int fd, void *buffer, size_t bufSize);

#endif // FUNCTIONS_H
