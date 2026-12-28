#include "game.h"

#include "display.h"

#include <stdio.h>
#include <stdlib.h>

const struct Point MOVE_NONE = {.x=0, .y=0};
const struct Point MOVE_UP = {.x=0, .y=-1};
const struct Point MOVE_DOWN = {.x=0, .y=1};
const struct Point MOVE_RIGHT = {.x=1, .y=0};
const struct Point MOVE_LEFT = {.x=-1, .y=0};

void move(struct Rect* rect, struct Point direction, int steps) {
    rect->pos->x += direction.x * steps;
    rect->pos->y += direction.y * steps;
}

int isColl(struct Rect* rect1, struct Rect* rect2) {
    const int r1x = rect1->pos->x;
    const int r1y = rect1->pos->y;
    const int r1w = rect1->siz->w;
    const int r1h = rect1->siz->h;

    const int r2x = rect2->pos->x;
    const int r2y = rect2->pos->y;
    const int r2w = rect2->siz->w;
    const int r2h = rect2->siz->h;

    int collh = (r2x+r2w > r1x && r2x+r2w < r1x+r1w) ||
        (r1x+r1w > r2x && r1x+r1w < r2x+r2w);
    int collv = (r2y+r2h > r1y && r2y+r2h < r1y+r1h) ||
        (r1y+r1h > r2y && r1y+r1h < r2y+r2h);
    return collh && collv;
}

void print(struct Rect rect) {
    printf(
        "Rect{x=%d,y=%d,w=%d,h=%d}\n",
        rect.pos->x, rect.pos->y, rect.siz->w, rect.siz->h
    );
}

void randomPos(struct Rect* rect) {
    rect->pos->x = rand() % (WINDOW_WIDTH-rect->siz->w);
    rect->pos->y = rand() % (WINDOW_HEIGHT-rect->siz->h);
}
