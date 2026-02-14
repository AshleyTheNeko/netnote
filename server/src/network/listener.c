
#include "network.h"
#include "terrain.h"
#include "players.h"
#include "protocol.h"
#include <arpa/inet.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

static int handle_connect(file_descriptor_t server, fd_set *sockets, int *max_fd, game_state_t *state) {
    struct sockaddr_in client_settings;

    file_descriptor_t client = accept(server, (struct sockaddr *)&client_settings, (socklen_t[1]){sizeof(struct sockaddr_in)});
    if (client == -1) {
        perror("");
        return (-1);
    }
    safe_fd_set(client, sockets, max_fd);

    char color = 90 + (rand() % 10);
    players_broadcast(&(packet_t){.command = JOIN, .player_id = client, .data.join.color = color}, state->players);
    printf("Player %d connect.\n", client);

    // give map and other players pos
    make_and_send_packet(client, &(packet_t){.command = JOIN, .player_id = client, .data.join.color = color});
    for (player_t *tmp = state->players; tmp; tmp = tmp->next) {
        make_and_send_packet(client, &(packet_t){.command = JOIN, .player_id = tmp->socket, .data.join.color = tmp->color});
        make_and_send_packet(client,
            &(packet_t){.command = PLAYER_MOVE, .player_id = tmp->socket, .data.move.x = tmp->position.x, .data.move.y = tmp->position.y});
    }

    // read terrain with read line terrain function and send it via draw packets
    terrain_bit_t line[state->terrain_size.x];
    int line_size;
    for (int y = 0; y < state->terrain_size.y; y++) {
        line_size = read_terrain_line(state->terrain, (vector_t){0, state->terrain_size.x}, y, line);
        for (int i = 0; i < line_size; i++) {
            make_and_send_packet(client,
                &(packet_t){.command = DRAW,
                    .player_id = client,
                    .data.draw = {line[i].pos.x, line[i].pos.y, line[i].color, line[i].background, line[i].character}});
        }
    }

    player_push(&(state->players), client, color);
    return 0;
}

static player_t *handle_disconnect(player_t *leaving, game_state_t *state, fd_set *sockets, int *max_fd) {
    player_t *next = NULL;
    file_descriptor_t out_sock = leaving->socket;

    printf("Player %d disconnect.\n", leaving->socket);

    file_descriptor_t tmp_socket = leaving->socket;
    close(leaving->socket);
    safe_fd_clr(leaving->socket, sockets, max_fd);

    if (leaving == state->players) {
        state->players = player_pop(leaving);
        next = state->players;
    } else
        next = player_pop(leaving);

    players_broadcast(&(packet_t){.command = LEAVE, .player_id = out_sock}, state->players);

    return (next);
}

int listen_clients(file_descriptor_t server, game_state_t *state) {
    int max_fd;
    fd_set sockets;
    fd_set read_ready;
    int receive_size;
    uint8_t buffer[8];
    packet_t packet;

    FD_ZERO(&sockets);
    safe_fd_set(server, &sockets, &max_fd);

    while (1) {
        read_ready = sockets;

        if (select(max_fd + 1, &read_ready, NULL, NULL, &(struct timeval){0, 3000}) < 0) {
            perror("select");
            return (-1);
        }
        if (FD_ISSET(server, &read_ready)) {
            if (handle_connect(server, &sockets, &max_fd, state) == -1)
                return -1;
        }
        for (player_t *tmp = state->players; tmp;) {
            if (FD_ISSET(tmp->socket, &read_ready)) {
                receive_size = receive_and_parse_packet(tmp->socket, &packet);
                if (receive_size == -1) {
                    tmp = handle_disconnect(tmp, state, &sockets, &max_fd);
                    memset(&packet, 0, sizeof(packet_t));
                    continue;
                }
                if (receive_size == -2) {
                    printf("Packet error from %d\n", tmp->socket);
                    memset(&packet, 0, sizeof(packet_t));
                    continue;
                }
                packet.player_id = tmp->socket;
                apply_packet(state, &packet);
                memset(&packet, 0, sizeof(packet_t));
            }
            tmp = tmp->next;
        }
    }
    return (0);
}