#pragma once
#include <stdint.h>
#include <stddef.h>

typedef int file_descriptor_t;

typedef enum command {
    PLAYER_MOVE = 1,
    DRAW,
    JOIN,
    LEAVE,
    COLOR,
} socket_command_t;

typedef struct {
    uint8_t command;
    uint8_t player_id;

    union {
        struct {
            int16_t x;
            int16_t y;
        } move;

        struct {
            int16_t x;
            int16_t y;
            uint8_t foreground;
            uint8_t background;
            char character;
        } draw;

        struct {
            uint8_t color;
        } join;

        struct {
            uint8_t color;
        } color;
    } data;

} packet_t;

static const int PACKET_SIZES[] = {
    [PLAYER_MOVE] = 5,
    [DRAW] = 8,
    [JOIN] = 2,
    [LEAVE] = 1,
    [COLOR] = 2,
};

int compile_packet(const packet_t *packet, uint8_t *out);
int parse_packet(const uint8_t *buffer, size_t len, packet_t *out);
int receive_and_parse_packet(file_descriptor_t fd, packet_t *out);
int make_and_send_packet(file_descriptor_t socket, const packet_t *packet);

/*
================================================================================
SOCKET PROTOCOL
================================================================================

+------HEADER------+
| ID (4) | CMD (4) |
+------------------+

CMD  = header & 0x0F
ID   = (header >> 4) & 0x0F

================================================================================
COMMAND TABLE
================================================================================

| Command Name | CMD | Header | Arg1      | Arg2      | Arg3       | Arg4       | Arg5 | Total |
|--------------|-----|--------|-----------|-----------|------------|------------|------|-------|
| PLAYER_MOVE  |  1  | 1 byte | int16 X   | int16 Y   | -          | -          | -    | 5 B   |
| PLAYER_JUMP  |  2  | 1 byte | -         | -         | -          | -          | -    | 1 B   |
| CURSOR_MOVE  |  3  | 1 byte | int16 X   | int16 Y   | -          | -          | -    | 5 B   |
| DRAW         |  4  | 1 byte | int16 X   | int16 Y   | foreground | background | char | 8 B   |
| JOIN         |  5  | 1 byte | color     | -         | -          | -          | -    | 2 B   |
| LEAVE        |  5  | 1 byte | -         | -         | -          | -          | -    | 1 B   |
| COLOR        |  6  | 1 byte | color     | -         | -          | -          | -    | 2 B   |

Integers must be sent in network byte order

================================================================================
NOTES
================================================================================

- Up to 16 commands and 16 players
- Player spawn point is always (3,3)

================================================================================
*/