#include "types.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

vector_t get_term_size(void) {
    struct winsize size;

    if (ioctl(STDIN_FILENO, TIOCGWINSZ, &size) != 0 && ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) != 0 &&
        ioctl(STDERR_FILENO, TIOCGWINSZ, &size) != 0) {
        fprintf(stderr, "ioctl() failed (%d): %s\n", errno, strerror(errno));
        return (vector_t){-1, -1};
    }

    return (vector_t){size.ws_col, size.ws_row};
}

vector_t camera_project(vector_t point, camera_t *camera) {
    vector_t result;

    result.x = abs(point.x - camera->top_left.x);
    result.y = abs(point.y - camera->top_left.y);

    if (result.x > camera->size.x || result.y > camera->size.y || result.x < 0 || result.y < 0) {
        fprintf(stderr, "wrong coords");
        return (vector_t){-1, -1};
    }
    return result;
}

void keep_cam_on_player(vector_t self_pos, camera_t *camera) {
    // later use this for edge collision
    camera->top_left.x = self_pos.x - (camera->size.x / 2);
    camera->top_left.y = self_pos.y + (camera->size.y / 2);
}