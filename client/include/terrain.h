#pragma once

#include "types.h"

void write_change_to_terrain(uint8_t **terrain, terrain_bit_t change);
int read_terrain_line(uint8_t **terrain, vector_t beginning_end, int line, terrain_bit_t *out);