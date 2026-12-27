#include <stdio.h>
#include <stdlib.h>

#include "display.h"
#include "game.h"

int main() {
    struct Point pos = {.x = 0, .y = 0};
    struct Size siz = {.w = 10, .h = 10};
    struct Rect rect1 = {.pos = &pos, .siz = &siz};

    move(&rect1, MOVE_UP, 2);
    move(&rect1, MOVE_RIGHT, 3);

    print(rect1);

    return 0;
}
