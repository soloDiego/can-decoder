#include <stdio.h>
#include <stdlib.h>

#include <sys/socket.h>
#include <unistd.h>

#include <linux/can.h>


int main() {
    int sfd;
    sfd = socket(AF_CAN, SOCK_RAW, CAN_RAW);
    if (sfd == -1) {
        perror("socket returned -1");
        return EXIT_FAILURE;
    }
    printf("socket fd: %d\n", sfd);
    close(sfd);
    return 0;
}
