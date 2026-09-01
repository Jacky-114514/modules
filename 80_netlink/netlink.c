#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <linux/netlink.h>



int main(int argc, char *argv) {

    int ret;
    struct sockaddr_nl *nl;
    int len = 0;
    char buf[4096] = {0};
    int i = 0;

    bzero(nl, sizeof(struct sockaddr_nl));

    nl->nl_family = AF_NETLINK;
    nl->nl_pid = 0;
    nl->nl_groups = 1;

    int socket_fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_KOBJECT_UEVENT);
    if (socket_fd < 0) {
        printf("socket error\n");
        return -1;
    }

    ret = bind(socket_fd, (struct sockaddr *)nl, sizeof(struct sockaddr_nl));
    if (ret < 0) {
        printf("bind error\n");
        return -1;
    }

    while(1) {
        bzero(buf, 4096);

        len = recv(socket_fd, buf, 4096, 0);

        for (i = 0; i < len; i++) {
            if (*(buf + i) == '\0') {
                buf[i] = '\n';
            }
        }

        printf("%s\n", buf);
    }

    return 0;
}