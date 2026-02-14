#pragma once

#include "protocol.h"
#include "types.h"

void player_push(player_t **players, file_descriptor_t new_socket, uint8_t color);
player_t *player_pop(player_t *array);
int player_move(game_state_t *state, vector_t new_pos, int player_id);
player_t *player_get_by_id(player_t *players, int id);