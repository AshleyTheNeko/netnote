#include "types.h"
#include <stdint.h>
#include <stdlib.h>
//DEBUG
#include <stdio.h>

int generate_terrain(vector_t size, uint8_t ***terrain) {
    *terrain = calloc(size.y, sizeof(void *));
    if (!terrain)
        return -1;

    for (int i = 0; i < size.y; i++) {
        (*terrain)[i] = calloc(size.x, sizeof(uint8_t) * 3);
        if (!(*terrain)[i])
            return -1;
    }
    return 0;
}

void free_terrain(vector_t size, uint8_t **terrain) {
    for (int i = 0; i < size.y; i++) {
        free(terrain[i]);
    }
    free(terrain);
}

void write_change_to_terrain(uint8_t **terrain, terrain_bit_t change) {
    terrain[change.pos.y][change.pos.x * 3] = change.color;
    terrain[change.pos.y][change.pos.x * 3 + 1] = change.background;
    terrain[change.pos.y][change.pos.x * 3 + 2] = change.character;
}

int read_terrain_line(uint8_t **terrain, vector_t beginning_end, int line, terrain_bit_t *out) {
    int out_index = 0;

    for (int i = beginning_end.x; i < beginning_end.y; i++) {
            terrain[line][i * 3 + 1], terrain[line][i * 3 + 2];
        if (terrain[line][i * 3 + 2] != 0) {
            out[out_index].color = terrain[line][i * 3];
            out[out_index].background = terrain[line][i * 3 + 1];
            out[out_index].character = terrain[line][i * 3 + 2];
            out[out_index].pos = (vector_t){i, line};
            out_index++;
        }
    }
    return out_index;
}