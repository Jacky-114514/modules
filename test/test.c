#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define DEVICE_PATH "/dev/my_drv"

int main(void)
{
	int fd;
	ssize_t ret;
	char read_buf[256] = {0};
	const char *write_buf = "message from test program\n";

	fd = open(DEVICE_PATH, O_RDWR);
	if (fd < 0) {
		perror("open");
		return EXIT_FAILURE;
	}

	ret = write(fd, write_buf, strlen(write_buf));
	if (ret < 0) {
		perror("write");
		close(fd);
		return EXIT_FAILURE;
	}

	printf("write success: %zd bytes\n", ret);

	/*
	 * 当前驱动使用 no_llseek，
	 * 因此不能在同一个 fd 上使用 lseek(fd, 0, SEEK_SET)。
	 *
	 * 关闭后重新打开，文件位置会重新从 0 开始。
	 */
	close(fd);

	fd = open(DEVICE_PATH, O_RDONLY);
	if (fd < 0) {
		perror("open for read");
		return EXIT_FAILURE;
	}

	ret = read(fd, read_buf, sizeof(read_buf) - 1);
	if (ret < 0) {
		perror("read");
		close(fd);
		return EXIT_FAILURE;
	}

	read_buf[ret] = '\0';

	printf("read success: %zd bytes\n", ret);
	printf("data: %s", read_buf);

	close(fd);

	return EXIT_SUCCESS;
}