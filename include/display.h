#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#define WINDOW_TITLE "Victims 2 Lite"
#define WINDOW_X 0
#define WINDOW_Y 0
#define WINDOW_WIDTH 700
#define WINDOW_HEIGHT 500

struct Display {
    SDL_Window* win;
    SDL_Renderer* rendr;
    SDL_Texture* backgr;
};

struct DrawableRect {
    struct Rect* rect;
    SDL_Texture* textr;
};

struct DrawableText {
    SDL_Surface* surfaceMessage;
    SDL_Texture* message;
    char* text;
    SDL_Rect* rect;
    TTF_Font* font;
    SDL_Color color;
};

void draw(struct Display* display, struct DrawableRect* rect);

void initializeDisplay(struct Display* display);

void destroyDisplay(struct Display* display);

void destroyDrawableRect(struct DrawableRect* drect);

void initDrawableText(struct Display* display, struct DrawableText* dtext, SDL_Rect* rect, char* text);

void drawText(struct Display* display, struct DrawableText* dtext);

void destroyDrawableText(struct Display* display, struct DrawableText* dtext);
