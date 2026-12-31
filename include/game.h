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
    Point* pos_p;
    Size* siz_p;
} Rect;

extern const Point MOVE_UP;
extern const Point MOVE_DOWN;
extern const Point MOVE_RIGHT;
extern const Point MOVE_LEFT;

void move(Rect* rect_p, Point direction, int steps);

int isColl(Rect* rect1_p, Rect* rect2_p);

void print(Rect rect);

void randomPos(Rect* rect_p);

int isOutOfWin(Rect* rect_p);

Point randomDirection();
