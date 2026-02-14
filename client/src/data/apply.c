#include "player.h"
#include "protocol.h"
#include "terrain.h"
#include "types.h"

void apply_packet(state_t *state, packet_t *packet) {
    switch (packet->command) {
        case PLAYER_MOVE:
            state->refresh_needed = 1;
            player_move(state, (vector_t){packet->data.move.x, packet->data.move.y}, packet->player_id);
            break;
        case JOIN:
            state->refresh_needed = 1;
            if (!state->players) {
                state->self_id = packet->player_id;
                state->self_pos = (vector_t){3, 3};
            }
            player_push(&state->players, packet->data.join.color, packet->player_id, (vector_t){3, 3});
            break;
        case LEAVE:
            state->refresh_needed = 1;
            player_remove_id(&state->players, packet->player_id);
            break;
        case COLOR:
            state->refresh_needed = 1;
            player_t *player = player_get_by_id(state->players, packet->player_id);
            if (player)
                player->color = packet->data.color.color;
            break;
        case DRAW:
            state->refresh_needed = 1;
            write_change_to_terrain(state->terrain,
                (terrain_bit_t){.color = packet->data.draw.foreground,
                    .background = packet->data.draw.background,
                    .character = packet->data.draw.character,
                    .pos = (vector_t){packet->data.draw.x, packet->data.draw.y}});
            break;
    }
}