#include "main.h"
#include "terrain.h"
#include <stdlib.h>
#include <sys/socket.h>
#include <time.h>

int main(int argc, char *argv[]) {
    game_state_t state = {0};
    file_descriptor_t socket_fd = get_server_socket(argc == 2 ? atoi(argv[1]) : 3333);

    state.terrain_size = (vector_t){100, 30};
    if (generate_terrain(state.terrain_size, &(state.terrain)) == -1) {
        return 1;
    }

    srand(time(NULL));
    if (socket_fd == -1)
        return (1);
    return (listen_clients(socket_fd, &state));
}
