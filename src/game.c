#include "game.h"

#include "display.h"

#include <stdio.h>

const Point MOVE_UP = {.x=0, .y=-1};
const Point MOVE_DOWN = {.x=0, .y=1};
const Point MOVE_RIGHT = {.x=1, .y=0};
const Point MOVE_LEFT = {.x=-1, .y=0};

Point randomDirection() {
    switch((int)(rand() % 4)) {
        case 0: return MOVE_UP;    break;
        case 1: return MOVE_DOWN;  break;
        case 2: return MOVE_LEFT;  break;
        case 3: return MOVE_RIGHT; break;
    }
    return (Point){0, 0};
}

void move(Rect* rect_p, Point direction, int steps) {
    rect_p->pos_p->x += direction.x * steps;
    rect_p->pos_p->y += direction.y * steps;
}

/**
 * Detecs collision between rect1 and rect2
 */
int isColl(Rect* rect1_p, Rect* rect2_p) {
    const int r1x = rect1_p->pos_p->x;
    const int r1y = rect1_p->pos_p->y;
    const int r1w = rect1_p->siz_p->w;
    const int r1h = rect1_p->siz_p->h;

    const int r2x = rect2_p->pos_p->x;
    const int r2y = rect2_p->pos_p->y;
    const int r2w = rect2_p->siz_p->w;
    const int r2h = rect2_p->siz_p->h;

    int collh =
        (r2x+r2w > r1x && r2x+r2w < r1x+r1w) ||
        (r1x+r1w > r2x && r1x+r1w < r2x+r2w);
    int collv =
        (r2y+r2h > r1y && r2y+r2h < r1y+r1h) ||
        (r1y+r1h > r2y && r1y+r1h < r2y+r2h);
    return collh && collv;
}

void print(Rect rect) {
    printf("Rect{x=%d,y=%d,w=%d,h=%d}\n",
        rect.pos_p->x, rect.pos_p->y, rect.siz_p->w, rect.siz_p->h);
}

void randomPos(Rect* rect_p) {
    rect_p->pos_p->x = rand() % (WINDOW_WIDTH-rect_p->siz_p->w);
    rect_p->pos_p->y = rand() % (WINDOW_HEIGHT-rect_p->siz_p->h);
}

int isOutOfWin(Rect* rect_p) {
    return
        rect_p->pos_p->x > WINDOW_WIDTH  || rect_p->pos_p->x + rect_p->siz_p->w < 0 ||
        rect_p->pos_p->y > WINDOW_HEIGHT || rect_p->pos_p->y + rect_p->siz_p->h < 0;
}
