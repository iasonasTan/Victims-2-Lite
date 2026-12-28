#pragma once

/*
 * Holds two integer representing the coordinates
 */
struct Point {
    int x;
    int y;
};

/**
 * Holds two integers representing the two measurements
 */
struct Size {
    int w;
    int h;
};

/**
 * Holds a Point and a Size.
 * Represents a rectangle.
 */
struct Rect {
    struct Point* pos;
    struct Size* siz;
};

extern const struct Point MOVE_NONE;
extern const struct Point MOVE_UP;
extern const struct Point MOVE_DOWN;
extern const struct Point MOVE_RIGHT;
extern const struct Point MOVE_LEFT;

void move(struct Rect* rect, struct Point direction, int steps);

int isColl(struct Rect* rect1, struct Rect* rect2);

void print(struct Rect rect);

void randomPos(struct Rect* rect);
