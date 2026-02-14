#include "network.h"
#include "protocol.h"
#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

void player_push(player_t **players, file_descriptor_t new_socket, uint8_t color) {
    player_t *new;

    new = calloc(1, sizeof(player_t));
    if (*players)
        (*players)->prev = new;
    new->next = *players;
    new->socket = new_socket;
    new->position = (vector_t){3, 3};
    new->color = color;
    *players = new;
}

player_t *player_pop(player_t *player) {
    player_t *tmp = player ? player->next : NULL;

    if (player->prev)
        player->prev->next = player->next;
    if (player->next)
        player->next->prev = player->prev;
    free(player);
    return (tmp);
}

player_t *player_get_by_id(player_t *players, int id) {
    for (player_t *tmp = players; tmp; tmp = tmp->next) {
        if (tmp->socket == id)
            return (tmp);
    }
    return (NULL);
}

void players_broadcast(packet_t *packet, player_t *players) {
    uint8_t buffer[8];
    uint8_t size = compile_packet(packet, buffer);

    for (player_t *tmp = players; tmp; tmp = tmp->next) {
        send(tmp->socket, buffer, size, 0);
    }
}

int player_move(game_state_t *state, vector_t new_pos, int player_id) {
    player_t *player = player_get_by_id(state->players, player_id);
    if (new_pos.x >= state->terrain_size.x || (new_pos.y + 1) >= state->terrain_size.y || new_pos.x < 2 || new_pos.y < 1 || !player)
        return 0;
    player->position = new_pos;
    return 1;
}