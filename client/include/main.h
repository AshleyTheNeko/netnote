#pragma once

#include "types.h"

int generate_terrain(vector_t size, uint8_t ***terrain);
file_descriptor_t connect_to_server(char *address, int port);
vector_t get_term_size(void);
void enable_raw_mode();
int read_server(state_t *state);
void render(state_t *state);
int process_input(state_t *state);
void free_terrain(vector_t size, uint8_t **terrain);