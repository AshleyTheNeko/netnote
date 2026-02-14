#pragma once
#include <stdint.h>

typedef int file_descriptor_t;

typedef struct vector {
    int x;
    int y;
} vector_t;

typedef struct player {
    vector_t position;
    file_descriptor_t socket;
    uint8_t color;
    struct player *next;
    struct player *prev;
} player_t;

typedef struct terrain_bit {
    uint8_t color;
    uint8_t background;
    uint8_t character;
    vector_t pos;
} terrain_bit_t;

typedef struct state {
    vector_t terrain_size;
    player_t *players;
    uint8_t **terrain;
} game_state_t;