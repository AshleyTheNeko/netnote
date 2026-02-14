#pragma once

#include "types.h"

file_descriptor_t get_server_socket(int port_number);
int listen_clients(file_descriptor_t server, game_state_t *state);