#include "socket.h"
#include "types.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

file_descriptor_t connect_to_server(char *address, int port) {
    int sock;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return (-1);
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, address, &serv_addr.sin_addr) <= 0) {
        perror("address");
        return (-1);
    }
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return (-1);
    }
    return (sock);
}

int read_server(state_t *state) {
    fd_set read_ready;
    FD_ZERO(&read_ready);
    size_t receive_size;
    uint8_t buffer[8];
    packet_t packet;

    while (1) {
        FD_SET(state->server, &read_ready);
        if (select(state->server + 1, &read_ready, NULL, NULL, &(struct timeval){0, 0}) < 0) {
            perror("select");
            return (1);
        }

        if (FD_ISSET(state->server, &read_ready)) {
            receive_size = receive_and_parse_packet(state->server, &packet);
            if (receive_size == -1) {
                fprintf(stderr, "Server disconnected.\n");
                return (1);
            }
            if (receive_size == -2) {
                printf("Packet error from server\n");
                continue;
            }
            apply_packet(state, &packet);
            memset(&packet, 0, sizeof(packet_t));
        } else
            return 0;
    }
    return 0;
}