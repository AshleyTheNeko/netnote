#pragma once

#include "types.h"

vector_t get_term_size(void);
void keep_cam_on_player(vector_t self_pos, camera_t *camera);
vector_t camera_project(vector_t point, camera_t *camera);