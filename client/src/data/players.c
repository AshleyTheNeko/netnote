#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void player_push(player_t **players, int color, int id, vector_t initial_pos) {
    player_t *new;

    new = calloc(1, sizeof(player_t));
    if (*players)
        (*players)->prev = new;
    new->next = *players;
    new->color = color;
    new->position = initial_pos;
    new->id = id;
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
        if (tmp->id == id) {
            return (tmp);
        }
    }
    return (NULL);
}

void player_remove_id(player_t **players, int id) {
    player_t *leaving = player_get_by_id(*players, id);

    if (leaving == *players) {
        *players = player_pop(leaving);
    } else
        player_pop(leaving);
}

void player_move(state_t *state, vector_t new_pos, int player_id) {
    player_t *player = player_get_by_id(state->players, player_id);

    if (player_id == state->self_id)
        state->self_pos = new_pos;
    player->position = new_pos;
}