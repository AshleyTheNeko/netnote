#pragma once

#include "types.h"
#include "protocol.h"
#include <stddef.h>
#include <stdint.h>

void apply_packet(state_t *state, packet_t *packet);