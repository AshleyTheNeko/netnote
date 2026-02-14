#include "network.h"
#include "terrain.h"
#include "players.h"
#include "protocol.h"
#include "types.h"

void apply_packet(game_state_t *state, packet_t *packet) {
    switch (packet->command) {
        case PLAYER_MOVE:
            if (player_move(state, (vector_t){packet->data.move.x, packet->data.move.y}, packet->player_id)) {
                players_broadcast(
                    &(packet_t){.command = PLAYER_MOVE, .player_id = packet->player_id, .data.move = packet->data.move}, state->players);
            }
            break;
        case COLOR:
            player_t *player = player_get_by_id(state->players, packet->player_id);
            if (player) {
                player->color = packet->data.color.color;
                players_broadcast(
                    &(packet_t){.command = COLOR, .player_id = packet->player_id, .data.color = packet->data.color}, state->players);
            }
            break;
        case DRAW:
            write_change_to_terrain(state->terrain,
                (terrain_bit_t){.color = packet->data.draw.foreground,
                    .background = packet->data.draw.background,
                    .character = packet->data.draw.character,
                    .pos = (vector_t){packet->data.draw.x, packet->data.draw.y}});
            players_broadcast(&(packet_t){.command = DRAW, .player_id = packet->player_id, .data.draw = packet->data.draw}, state->players);
            break;
    }
}