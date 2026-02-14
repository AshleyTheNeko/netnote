#pragma once

#include "protocol.h"
#include "types.h"
#include <stddef.h>
#include <sys/select.h>

void players_broadcast(packet_t *packet, player_t *players);
int receive_packet(file_descriptor_t fd, uint8_t *buffer);
void apply_packet(game_state_t *state, packet_t *packet);

int safe_fd_set(int fd, fd_set *fds, int *max_fd);
int safe_fd_clr(int fd, fd_set *fds, int *max_fd);