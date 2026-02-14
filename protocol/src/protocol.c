#include "protocol.h"
#include <arpa/inet.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

int compile_packet(const packet_t *packet, uint8_t *out) {
    uint8_t buffer[8];
    size_t size = PACKET_SIZES[packet->command];
    int16_t net_x = 0;
    int16_t net_y = 0;

    uint8_t header = ((packet->player_id & 0xF) << 4) | (packet->command & 0xF);

    buffer[0] = header;

    switch (packet->command) {
        case PLAYER_MOVE:
            net_x = htons(packet->data.move.x);
            net_y = htons(packet->data.move.y);

            memcpy(&buffer[1], &net_x, 2);
            memcpy(&buffer[3], &net_y, 2);

            break;
            ;
        case DRAW:
            net_x = htons(packet->data.draw.x);
            net_y = htons(packet->data.draw.y);

            memcpy(&buffer[1], &net_x, 2);
            memcpy(&buffer[3], &net_y, 2);

            buffer[5] = packet->data.draw.foreground;
            buffer[6] = packet->data.draw.background;
            buffer[7] = packet->data.draw.character;

            break;
        case JOIN:
            buffer[1] = packet->data.join.color;
            break;
        case LEAVE:
            break;
        case COLOR:
            buffer[1] = packet->data.color.color;
            break;
        default:
            return -1;
    }

    memcpy(out, buffer, size);
    return (size);
}

int parse_packet(const uint8_t *buffer, size_t len, packet_t *out) {
    if (len < 1)
        return -2;

    uint8_t header = buffer[0];

    out->command = header & 0xF;
    out->player_id = (header >> 4) & 0xF;

    size_t size = PACKET_SIZES[out->command];

    switch (out->command) {
        case PLAYER_MOVE:
            if (len != size)
                return -2;

            int16_t net_x, net_y;

            memcpy(&net_x, &buffer[1], 2);
            memcpy(&net_y, &buffer[3], 2);

            int16_t x = ntohs(net_x);
            int16_t y = ntohs(net_y);

            out->data.move.x = x;
            out->data.move.y = y;

            break;
        case DRAW:
            if (len != size)
                return -2;

            memcpy(&net_x, &buffer[1], 2);
            memcpy(&net_y, &buffer[3], 2);

            out->data.draw.x = ntohs(net_x);
            out->data.draw.y = ntohs(net_y);

            out->data.draw.foreground = buffer[5];
            out->data.draw.background = buffer[6];
            out->data.draw.character = buffer[7];

            break;
        case COLOR:
            if (len != size)
                return -2;
            out->data.color.color = buffer[1];
            break;
        case JOIN:
            if (len != size)
                return -2;
            out->data.join.color = buffer[1];
            break;
        case LEAVE:
            if (len != size)
                return -2;
            break;
        default:
            return -2;
    }
    return 0;
}

int make_and_send_packet(file_descriptor_t socket, const packet_t *packet) {
    uint8_t buffer[8];
    int size = compile_packet(packet, buffer);
    if (size == -1)
        return -1;
    ssize_t sent = send(socket, buffer, size, 0);
    return (sent == (ssize_t)size) ? 0 : -1;
}

static int recv_all(file_descriptor_t fd, uint8_t *buffer, size_t size) {
    size_t total = 0;

    while (total < size) {
        ssize_t received = recv(fd, buffer + total, size - total, 0);

        if (received <= 0)
            return -1;

        total += received;
    }

    return 0;
}

static int receive_packet(file_descriptor_t fd, uint8_t *buffer) {
    uint8_t header;

    if (recv_all(fd, &header, 1) < 0)
        return -1;

    uint8_t command = header & 0x0F;

    size_t total_size = PACKET_SIZES[command];

    if (total_size == 0)
        return -1;

    uint8_t temp[8];
    temp[0] = header;

    if (total_size > 1) {
        if (recv_all(fd, &temp[1], total_size - 1) < 0)
            return -1;
    }

    memcpy(buffer, temp, total_size);
    return total_size;
}

int receive_and_parse_packet(file_descriptor_t fd, packet_t *out) {
    uint8_t buffer[8];
    int size = receive_packet(fd, buffer);
    if (size < 0)
        return -1;
    return parse_packet(buffer, size, out);
}