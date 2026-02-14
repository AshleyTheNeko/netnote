#include "network.h"
#include "types.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

static struct sockaddr_in get_settings(int port_number) {
    struct sockaddr_in settings = {0};

    settings.sin_addr = *((struct in_addr[1]){INADDR_ANY});
    settings.sin_family = AF_INET;
    settings.sin_port = htons(port_number);
    return (settings);
}

file_descriptor_t get_server_socket(int port_number) {
    struct sockaddr_in settings = get_settings(port_number);
    int server = socket(AF_INET, SOCK_STREAM, getprotobyname("TCP")->p_proto);

    if (server == -1) {
        perror("");
        return (-1);
    }
    if (bind(server, (struct sockaddr *)&settings, sizeof(settings)) == -1) {
        perror("");
        return (-1);
    }
    if (listen(server, 50) < 0) {
        perror("");
        return (-1);
    }
    return (server);
}

int safe_fd_set(int fd, fd_set *fds, int *max_fd) {
    FD_SET(fd, fds);
    if (fd > *max_fd)
        *max_fd = fd;
    return 0;
}

int safe_fd_clr(int fd, fd_set *fds, int *max_fd) {
    FD_CLR(fd, fds);
    if (fd == *max_fd)
        (*max_fd)--;
    return 0;
}