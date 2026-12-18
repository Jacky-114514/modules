#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int fd;
int len;
int ret;
char gpio_path[100];

int gpio_export(char *argv) {

    fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd < 0) {
        perror("open /sys/class/gpio/export failed\n");
        return fd;
    }

    len = strlen(argv);
    ret = write(fd, argv, len);
    if (ret < 0) {
        perror("write /sys/class/gpio/export failed\n");
        return ret;
    }
    close(fd);
}

int gpio_unexport(char *argv) {

    fd = open("/sys/class/gpio/unexport", O_WRONLY);
    if (fd < 0) {
        perror("open /sys/class/gpio/unexport failed\n");
        return fd;
    }

    len = strlen(argv);
    ret = write(fd, argv, len);
    if (ret < 0) {
        perror("write /sys/class/gpio/unexport failed\n");
        return ret;
    }
    close(fd);
}

int gpio_ctrl(char *arg, char *val) {

    char file_path[100];
    sprintf(file_path, "%s/%s", gpio_path, arg);

    fd = open(file_path, O_WRONLY);
    if (fd < 0) {
        perror("open file_path failed\n");
        return fd;
    }

    len = strlen(val);
    ret = write(fd, val, len);
    if (ret < 0) {
        perror("write file_path failed\n");
        return ret;
    }
    close(fd);
}

int main (int argc, char *argv[]) {

    sprintf(gpio_path, "/sys/class/gpio/gpio%s", argv[1]);

    if (access(gpio_path, F_OK) == 0) {
        gpio_unexport(argv[1]);
    } else {
        gpio_export(argv[1]);
    }

    gpio_ctrl("direction", "out");
    gpio_ctrl("value", argv[2]);

    gpio_unexport(argv[1]);

    return 0 ;
}