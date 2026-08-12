#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>


int main (int argc, char *argv[]) {
    int fd;
    char buf[32];

    buf[0] = 1;

    fd = open("/dev/test_device", O_RDWR);
    if (fd < 0) {
        perror("open fd failed!\n");
        return fd;
    }

    write(fd, buf, sizeof(buf));

    printf("buf is: %s\n", buf);

    close(fd);

    return 0;
}