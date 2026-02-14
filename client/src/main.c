#define _POSIX_C_SOURCE 199309L
#include "main.h"
#include "player.h"
#include "socket.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <server_address> <server_port> [color]\n", argv[0]);
        return 1;
    }

    state_t state = {0};
    state.camera.size = get_term_size();
    if (state.camera.size.x == -1)
        return 1;

    file_descriptor_t socket = connect_to_server(argv[1], atoi(argv[2]));
    if (socket == -1)
        return 1;
    state.server = socket;

    state.terrain_size = (vector_t){100, 30};
    if (generate_terrain(state.terrain_size, &(state.terrain)) == -1) {
        close(socket);
        return 1;
    }

    state.color_choosing.foreground = 37;
    state.color_choosing.background = 40;

    if (argc == 4) {
        int color = atoi(argv[3]);
        if (color < 30 || color > 107) {
            fprintf(stderr, "Color must be between 30 and 107\n");
            close(socket);
            return 1;
        }
        packet_t packet = {.command = COLOR, .data.color.color = color};
        make_and_send_packet(socket, &packet);
    }

    enable_raw_mode();

    while (1) {
        if (read_server(&state))
            break;

        if (process_input(&state))
            break;

        render(&state);

        // ~16ms = 60 FPS
        nanosleep(&(struct timespec){0, 16 * 1000000}, NULL);
    }

    close(socket);
    free_terrain(state.terrain_size, state.terrain);
    return 0;
}