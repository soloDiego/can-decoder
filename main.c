// SPDX-License-Identifier: GPL-3.0-or-later
// enables ifreq definition in <net/if.h>
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include <linux/can.h>

int main() {
    int sfd;
    struct sockaddr_can addr;
    struct ifreq ifr;

    sfd = socket(AF_CAN, SOCK_RAW, CAN_RAW);

    if (sfd == -1) {
        perror("socket returned -1");
        return EXIT_FAILURE;
    }
    printf("socket fd: %d\n", sfd);

    char ifname[] = "vcan0";
    if (strlen(ifname) >= IFNAMSIZ) {
        fprintf(stderr, "Interface name %s too long. Max length %d\n", ifname, IFNAMSIZ - 1);
        return EXIT_FAILURE;
    }
    memcpy(ifr.ifr_name, ifname, strlen(ifname) + 1);

    if (ioctl(sfd, SIOCGIFINDEX, &ifr)) {
        perror("SIOCGIFINDEX returned -1");
        return EXIT_FAILURE;
    }
    printf("interface index: %d\n", ifr.ifr_ifindex);

    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(sfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind returned -1");
        return EXIT_FAILURE;
    }

    while(1) {
        struct can_frame frame;
        ssize_t nbytes;

        nbytes = read(sfd, &frame, sizeof(struct can_frame));

        if (nbytes < 0) {
            perror("can raw socket read");
            return 1;
        }

        if (nbytes < sizeof(struct can_frame)) {
            fprintf(stderr, "read: incomplete CAN frame\n");
            return 1;
        }

        if (frame.can_id & CAN_EFF_FLAG) {
            printf("EFF_CAN message ID: %X, frame len: %d\n", frame.can_id & CAN_EFF_MASK, frame.len);
        } else {
            printf("SFF_CAN message ID: %X, frame len: %d\n", frame.can_id & CAN_SFF_MASK, frame.len);
        }

        puts("can frame data:");
        for (int i = 0; i < frame.len; i++) {
            printf("%02X%s", frame.data[i], i == frame.len - 1 ? "\n" : " ");
        }
    }

    close(sfd);
    return 0;
}
