#include "input.h"
#include "player.h"
#include "socket.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios original;

static void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
}

void enable_raw_mode() {
    struct termios raw;

    tcgetattr(STDIN_FILENO, &original);
    atexit(disable_raw_mode);

    raw = original;

    raw.c_lflag &= ~(ICANON | ECHO);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    setbuf(stdout, NULL);
    printf("\e[?25l");
}

char read_input() {
    char read_char;
    int code = read(STDIN_FILENO, &read_char, 1);

    if (code != 1)
        return code;

    if (read_char == 27) {
        unsigned char sequence[2];

        int code_1 = read(STDIN_FILENO, &sequence[0], 1);
        if (!code_1)
            return read_char;
        int code_2 = read(STDIN_FILENO, &sequence[1], 1);

        if (sequence[0] == '[' && code_2 == 1) {
            switch (sequence[1]) {
                case 'A':
                    return UP;
                case 'B':
                    return DOWN;
                case 'C':
                    return RIGHT;
                case 'D':
                    return LEFT;
            }
        }
    }
    return (read_char);
}

static void navigate_color_picker(state_t *state, int foreground, int background) {
    // foreground is from 30 to 37 and from 90 to 97
    // background is from 40 to 47 and from 100 to 107
    // if foreground is 1, go to the next color
    // if foreground is -1, go to the previous color

    int index;

    if (state->color_choosing.foreground >= 30 && state->color_choosing.foreground <= 37)
        index = state->color_choosing.foreground - 30;
    else
        index = state->color_choosing.foreground - 90 + 8;

    index = (index + foreground + 16) % 16;

    if (index < 8)
        state->color_choosing.foreground = 30 + index;
    else
        state->color_choosing.foreground = 90 + (index - 8);

    if (state->color_choosing.background >= 40 && state->color_choosing.background <= 47)
        index = state->color_choosing.background - 40;
    else
        index = state->color_choosing.background - 100 + 8;

    index = (index + background + 16) % 16;

    if (index < 8)
        state->color_choosing.background = 40 + index;
    else
        state->color_choosing.background = 100 + (index - 8);
}

int process_input(state_t *state) {
    char input = read_input();

    if (state->mode == COLOR_M) {
        if (input == RIGHT) {
            state->color_choosing.mode = (state->color_choosing.mode - 1 + 2) % 2;
            state->refresh_needed = 1;
            return 0;
        }
        if (input == LEFT) {
            state->color_choosing.mode = (state->color_choosing.mode + 1) % 2;
            state->refresh_needed = 1;
            return 0;
        }
        if (input == UP) {
            navigate_color_picker(state, -(!state->color_choosing.mode), -state->color_choosing.mode);
            state->refresh_needed = 1;
            return 0;
        }
        if (input == DOWN) {
            navigate_color_picker(state, !state->color_choosing.mode, state->color_choosing.mode);
            state->refresh_needed = 1;
            return 0;
        }
    }

    if (input == RIGHT) {
        make_and_send_packet(state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x + 1, state->self_pos.y}});
        return 0;
    }
    if (input == LEFT) {
        make_and_send_packet(state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x - 1, state->self_pos.y}});
        return 0;
    }
    if (input == UP) {
        make_and_send_packet(state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x, state->self_pos.y + 1}});
        return 0;
    }
    if (input == DOWN) {
        make_and_send_packet(state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x, state->self_pos.y - 1}});
        return 0;
    }

    if (input == 27) { // ESC
        return 1;
    }

    if (input == 127) { // Backspace
        make_and_send_packet(
            state->server, &(packet_t){.command = DRAW, .data.draw = {state->self_pos.x - 1, state->self_pos.y, 32, 30, ' '}});
        make_and_send_packet(state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x - 1, state->self_pos.y}});
        return 0;
    }

    if (input == '\t') {
        state->mode = (state->mode == COLOR_M) ? DRAW_M : COLOR_M;
        state->refresh_needed = 1;
        return 0;
    }

    if (input == '\n' && state->mode == COLOR_M) {
        state->mode = DRAW_M;
        state->refresh_needed = 1;
        return 0;
    }

    if (state->mode == DRAW_M) {
        if (input >= 32 && input <= 126) {
            make_and_send_packet(state->server,
                &(packet_t){.command = DRAW,
                    .data.draw = {
                        state->self_pos.x, state->self_pos.y, state->color_choosing.foreground, state->color_choosing.background, input}});
            make_and_send_packet(
                state->server, &(packet_t){.command = PLAYER_MOVE, .data.move = {state->self_pos.x + 1, state->self_pos.y}});
        }
    }
    return 0;
}