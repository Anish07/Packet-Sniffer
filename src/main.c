
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>

static void print_eth(const unsigned char* buf) {
    printf("EtherType: 0x%02x%02x\n", buf[12], buf[13]);
}

int main(int argc, char** argv) {
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock < 0) { perror("socket"); return 1; }

    if (argc > 1) {
        struct ifreq ifr; memset(&ifr, 0, sizeof(ifr));
        strncpy(ifr.ifr_name, argv[1], IFNAMSIZ-1);
        if (ioctl(sock, SIOCGIFINDEX, &ifr) == -1) { perror("ioctl"); return 1; }
        struct sockaddr_ll saddr = {0};
        saddr.sll_family = AF_PACKET;
        saddr.sll_protocol = htons(ETH_P_ALL);
        saddr.sll_ifindex = ifr.ifr_ifindex;
        if (bind(sock, (struct sockaddr*)&saddr, sizeof(saddr)) == -1) { perror("bind"); return 1; }
    }

    unsigned char buf[65536];
    printf("Sniffing... Ctrl-C to stop.\n");
    while (1) {
        ssize_t n = recvfrom(sock, buf, sizeof(buf), 0, NULL, NULL);
        if (n <= 0) { perror("recvfrom"); break; }
        if (n >= 14) {
            print_eth(buf);
        }
        printf("Captured %zd bytes\n", n);
        fflush(stdout);
    }
    close(sock);
    return 0;
}
