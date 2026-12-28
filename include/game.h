#pragma once

struct Point {
    int x;
    int y;
};

struct Size {
    int w;
    int h;
};

struct Rect {
    struct Point* pos;
    struct Size* siz;
};

extern const struct Point MOVE_UP;
extern const struct Point MOVE_DOWN;
extern const struct Point MOVE_RIGHT;
extern const struct Point MOVE_LEFT;

void move(struct Rect* rect, struct Point direction, int steps);

int isColl(struct Rect* rect1, struct Rect* rect2);

void print(struct Rect rect);

void randomPos(struct Rect* rect);
