#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>



float ds18b20_get_temp(int data) {

    if ((data >> 11) & 0x01) {
        data = ~data + 1;
        data &= ~(0xF8 << 8);
        data = -data;
    } 

    return data * 0.0625;
}


int main (int argcm, char *argv[]) {
    int fd, data;
    


    fd = open("/dev/ds18b20", O_RDWR);
    if (fd < 0) {
        printf("open ds18b20 failed!\n");
        return -1;
    }

    while(1) {
        if (read(fd, &data, sizeof(data)) < 0) {
            printf("read读取数据失败!\n");
            return -1;
        }
        float temperature = ds18b20_get_temp(data);
        printf("温度为 %.4f\n", temperature);
    }

    close(fd);

    return 0;
}