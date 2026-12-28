#pragma once

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int w;
    int h;
} Size;

typedef struct {
    Point* pos;
    Size* siz;
} Rect;

extern const Point MOVE_UP;
extern const Point MOVE_DOWN;
extern const Point MOVE_RIGHT;
extern const Point MOVE_LEFT;

void move(Rect* rect, Point direction, int steps);

int isColl(Rect* rect1, Rect* rect2);

void print(Rect rect);

void randomPos(Rect* rect);
