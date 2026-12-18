#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>

#define GPIO_BASE_ADDR 0x27320000
#define GPIO0_C1_DR 0x00000004
#define GPIO0_C1_DDR 0x0000000C
#define SIZE_MAP 0x1000

void LED_ON(unsigned char *base) {
    *(volatile unsigned int *)(base + GPIO0_C1_DDR) |= 0x00020002;  // 设置bit1和bit17为输出
    *(volatile unsigned int *)(base + GPIO0_C1_DR) |= 0x00020002;  // 设置bit1和bit17为高电平，点亮LED
}

void LED_OFF(unsigned char *base) {
    *(volatile unsigned int *)(base + GPIO0_C1_DDR) |= 0x00020002;  // 设置bit1和bit17为输出
    *(volatile unsigned int *)(base + GPIO0_C1_DR) = 0x00020c00;  // 设置bit1和bit17为低电平，熄灭LED
}

int main (int argc, char *argv[]) {

    int fd, ret;
    unsigned char *map_base;

    fd = open("/dev/mem", O_RDWR);
    if (fd < 0) {
        perror("open /dev/mem failed!\n");
        return -1;
    }

    map_base = (unsigned char *)mmap(NULL, 0x1000, PROT_WRITE | PROT_READ, MAP_SHARED, fd, GPIO_BASE_ADDR);
    if (map_base < 0) {
        perror("mmap failed!\n");
        return -2;
    }


    while (1) {
        LED_ON(map_base);
        sleep(1);
        LED_OFF(map_base);
        sleep(1);
    }

    return 0 ;
}