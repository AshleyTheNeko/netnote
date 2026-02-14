#pragma once
#include <stdint.h>

typedef int file_descriptor_t;

typedef struct vector {
    int x;
    int y;
} vector_t;

typedef struct camera {
    vector_t top_left;
    vector_t size;
} camera_t;

typedef struct player {
    vector_t position;
    vector_t cursor;
    int color;
    int id;
    struct player *next;
    struct player *prev;
} player_t;

typedef enum mode {
    DRAW_M,
    COLOR_M,
} game_mode_t;

typedef struct terrain_bit {
    uint8_t color;
    uint8_t background;
    uint8_t character;
    vector_t pos;
} terrain_bit_t;

typedef struct color_choosing {
    int mode; // 0 foreground, 1 background
    int foreground;
    int background;
} color_choosing_t;

typedef struct state {
    vector_t terrain_size;
    uint8_t **terrain;
    camera_t camera;
    uint8_t refresh_needed;
    color_choosing_t color_choosing;

    player_t *players;
    int self_id;
    vector_t self_pos;

    file_descriptor_t server;

    game_mode_t mode;
} state_t;