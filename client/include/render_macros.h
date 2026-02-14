#pragma once

#define SCREEN_CLEAR() printf("\e[H\e[J")
#define SCREEN_HIDE_CURSOR() printf("\e[?25l")

#define MOVE_TO(x, y) printf("\e[%i;%iH", y, x)
#define MOVE_UP(x) printf("\e[%iA", x)
#define MOVE_DOWN(x) printf("\e[%iB", x)
#define MOVE_RIGHT(x) printf("\e[%iC", x)
#define MOVE_LEFT(x) printf("\e[%iD", x)

#define RESET_COLOR() printf("\e[0m")
#define COLOR(col) printf("\e[0;%im", col)
#define COLOR_BACK(col, back) printf("\e[0;%i;%im", col, back)