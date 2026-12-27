#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define WINDOW_TITLE "SDL Game"
#define WINDOW_X 0
#define WINDOW_Y 0
#define WINDOW_WIDTH 700
#define WINDOW_HEIGHT 500

struct Display {
    SDL_Window* win;
    SDL_Renderer* rendr;
};

struct DrawableRect {
    struct Rect* rect;
    SDL_Texture* textr;
};

void draw(struct Display* display, struct DrawableRect* rect);

void initializeDisplay(struct Display* display);

void destroyDisplay(struct Display* display);

void destroyDrawableRect(struct DrawableRect* drect);
