#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

#define WINDOW_TITLE "Victims 2 Lite"
#define WINDOW_X 0
#define WINDOW_Y 0
#define WINDOW_WIDTH 700
#define WINDOW_HEIGHT 500

typedef struct {
    SDL_Window* win;
    SDL_Renderer* rendr;
    SDL_Texture* backgr;
} Display;

typedef struct {
    Rect* rect;
    SDL_Texture* textr;
} DrawableRect;

typedef struct {
    SDL_Surface* surfaceMessage;
    SDL_Texture* message;
    char* text;
    SDL_Rect* rect;
    TTF_Font* font;
    SDL_Color color;
} DrawableText;

void initializeDisplay(Display* display);
void destroyDisplay(Display* display);

void draw(Display* display, DrawableRect* rect);
void destroyDrawableRect(DrawableRect* drect);

void initDrawableText(Display* display, DrawableText* dtext, SDL_Rect* rect, char* text);
void drawText(Display* display, DrawableText* dtext);
void destroyDrawableText(DrawableText* dtext);
