#include "camera.h"
#include "render_macros.h"
#include "terrain.h"
#include "types.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void draw_players(player_t *players, camera_t *camera) {
    vector_t position;

    if (!players)
        return;
    for (player_t *tmp = players; tmp; tmp = tmp->next) {
        if (tmp->position.x < camera->top_left.x + 1 || tmp->position.x > camera->top_left.x + camera->size.x ||
            tmp->position.y > camera->top_left.y - 2 || tmp->position.y < camera->top_left.y - camera->size.y)
            continue;
        position = camera_project(tmp->position, camera);
        COLOR(tmp->color);
        MOVE_TO(position.x, position.y);
        write(STDOUT_FILENO, "^", 1);
        MOVE_TO(position.x, position.y - 1);
        write(STDOUT_FILENO, "o", 1);
        RESET_COLOR();
    }
}

static void draw_boundaries(camera_t *camera, vector_t terrain_size) {
    uint8_t edge1;
    uint8_t edge2;
    vector_t transform;

    if ((camera->top_left.x <= 1) || ((camera->top_left.x + camera->size.x) > terrain_size.x)) {
        edge1 = camera->top_left.x < 1;
        edge2 = (camera->top_left.x + camera->size.x) > terrain_size.x;
        for (int y = camera->top_left.y; abs(y - camera->top_left.y) < camera->size.y; y--) {
            if (y > terrain_size.y || y < 0)
                continue;
            if (edge1) {
                transform = camera_project((vector_t){1, y}, camera);
                MOVE_TO(transform.x, transform.y);
                write(STDOUT_FILENO, "*", 1);
            }
            if (edge2) {
                transform = camera_project((vector_t){terrain_size.x, y}, camera);
                MOVE_TO(transform.x, transform.y);
                write(STDOUT_FILENO, "*", 1);
            }
        }
    }
    if ((camera->top_left.y < 0) || ((camera->top_left.y + camera->size.y) > terrain_size.y)) {
        edge1 = camera->top_left.y > terrain_size.y;
        edge2 = (camera->top_left.y - camera->size.y) < 1;
        for (int x = camera->top_left.x; abs(x - camera->top_left.x) < camera->size.x; x++) {
            if (x > terrain_size.x || x < 1)
                continue;
            if (edge1) {
                transform = camera_project((vector_t){x, terrain_size.y}, camera);
                MOVE_TO(transform.x, transform.y);
                write(STDOUT_FILENO, "*", 1);
            }
            if (edge2) {
                transform = camera_project((vector_t){x, 0}, camera);
                MOVE_TO(transform.x, transform.y);
                write(STDOUT_FILENO, "*", 1);
            }
        }
    }
}

static void draw_terrain(uint8_t **terrain, camera_t *camera, vector_t terrain_size) {
    terrain_bit_t line[terrain_size.x];
    vector_t transform;
    int line_size;

    int cam_top = camera->top_left.y;
    int cam_bottom = camera->top_left.y - camera->size.y;

    if (cam_top >= terrain_size.y)
        cam_top = terrain_size.y - 1;
    if (cam_bottom < 0)
        cam_bottom = 0;

    int cam_left = camera->top_left.x;
    int cam_right = camera->top_left.x + camera->size.x;

    if (cam_left < 0)
        cam_left = 0;
    if (cam_right >= terrain_size.x)
        cam_right = terrain_size.x - 1;

    for (int y = cam_top; y >= cam_bottom; y--) {
        line_size = read_terrain_line(terrain, (vector_t){cam_left, cam_right}, y, line);

        for (int i = 0; i < line_size; i++) {
            transform = camera_project(line[i].pos, camera);

            COLOR_BACK(line[i].color, line[i].background);
            MOVE_TO(transform.x, transform.y);
            write(STDOUT_FILENO, &line[i].character, 1);
            RESET_COLOR();
        }
    }
}

static void draw_color_picker(state_t *state) {
    int index = 0;
    for (int color = 30; color <= 97; color++) {
        COLOR(color);
        MOVE_TO(state->camera.size.x - 4, 1 + index);
        write(STDOUT_FILENO, "#", 1);
        if (color == state->color_choosing.foreground) {
            RESET_COLOR();
            MOVE_TO(state->camera.size.x - 5, 1 + index);
            write(STDOUT_FILENO, ">", 1);
        }
        if (color == 37)
            color = 89;
        index++;
    }

    index = 0;

    for (int color = 40; color <= 107; color++) {
        COLOR_BACK(state->color_choosing.foreground, color);
        MOVE_TO(state->camera.size.x - 2, 1 + index);
        write(STDOUT_FILENO, "#", 1);
        if (color == state->color_choosing.background) {
            RESET_COLOR();
            MOVE_TO(state->camera.size.x - 3, 1 + index);
            write(STDOUT_FILENO, ">", 1);
        }
        if (color == 47)
            color = 99;
        index++;
    }

    RESET_COLOR();
}

void render(state_t *state) {
    if (!state->refresh_needed)
        return;
    SCREEN_CLEAR();
    keep_cam_on_player(state->self_pos, &state->camera);
    draw_terrain(state->terrain, &state->camera, state->terrain_size);
    draw_boundaries(&state->camera, state->terrain_size);
    if (state->mode == COLOR_M)
        draw_color_picker(state);
    draw_players(state->players, &state->camera);
    state->refresh_needed = 0;
}