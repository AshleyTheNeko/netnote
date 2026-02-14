#pragma once

#include "types.h"

void player_push(player_t **players, int color, int id, vector_t initial_pos);
player_t *player_pop(player_t *array);
player_t *player_get_by_id(player_t *players, int id);
void player_remove_id(player_t **players, int id);
void player_move(state_t *state, vector_t new_pos, int player_id);