#pragma once

#include "types.h"

int generate_terrain(vector_t size, uint8_t ***terrain);
void free_terrain(vector_t size, uint8_t **terrain);
void write_change_to_terrain(uint8_t **terrain, terrain_bit_t change);
int read_terrain_line(uint8_t **terrain, vector_t beginning_end, int line, terrain_bit_t *out);