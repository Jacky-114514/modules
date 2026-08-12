#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>


int main (int argc, char *argv[]) {
    int fd;
    char buf1[32] = {0};
    char buf2[32] = "Data writing to kernel";

    fd = open("/dev/test_device", O_RDWR);
    if (fd < 0) {
        perror("open fd failed!\n");
        return fd;
    }

    printf("open success!\n");

    sleep(10);

    close(fd);

    return 0;
}