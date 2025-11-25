#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>

#define MY_IOCTL_MAGIC 'A'
#define IOCTL_CLEAR_BUFFER _IO(MY_IOCTL_MAGIC, 1)
#define IOCTL_GET_SIZE     _IOR(MY_IOCTL_MAGIC, 2, int)
#define IOCTL_SET_VALUE    _IOW(MY_IOCTL_MAGIC, 3, int)

int main()
{
    int fd = open("/dev/mychardev", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    printf("Testing ioctl on /dev/mychardev\n");

    int size;

    // Get size
    ioctl(fd, IOCTL_GET_SIZE, &size);
    printf("Current buffer size = %d\n", size);

    // Set value
    int new_val = 123;
    ioctl(fd, IOCTL_SET_VALUE, &new_val);
    printf("Updated 'value' to %d using ioctl\n", new_val);

    // Clear buffer
    ioctl(fd, IOCTL_CLEAR_BUFFER);
    printf("Buffer cleared using ioctl\n");

    close(fd);
    return 0;
}
