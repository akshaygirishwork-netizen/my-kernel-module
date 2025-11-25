#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <string.h>

int main()
{
    int fd;
    struct pollfd pfd;
    char buffer[1024];
    int ret;

    fd = open("/dev/mychardev", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    printf("Opened /dev/mychardev\n");

    pfd.fd = fd;
    pfd.events = POLLIN;    // we want to wait for read

    printf("Waiting for data using poll()...\n");

    ret = poll(&pfd, 1, -1);    // timeout = -1 (wait forever)
    if (ret < 0) {
        perror("poll");
        close(fd);
        return 1;
    }

    if (pfd.revents & POLLIN) {
        printf("Data is available!\n");

        int n = read(fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
        } else {
            buffer[n] = '\0';
            printf("Read %d bytes: %s\n", n, buffer);
        }
    }

    close(fd);
    return 0;
}

