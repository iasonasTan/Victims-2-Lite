#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

#define WINDOW_TITLE "Victims 2 Lite"
#define WINDOW_X 0
#define WINDOW_Y 0

extern int WINDOW_WIDTH;
extern int WINDOW_HEIGHT;

typedef struct {
    SDL_Window* win_p;
    SDL_Renderer* rendr_p;
    SDL_Texture* backgr_p;
} Display;

typedef struct {
    Rect* rect_p;
    SDL_Texture* textr_p;
} DrawableRect;

typedef struct {
    SDL_Surface* surfaceMessage_p;
    SDL_Texture* message_p;
    char* text_p;
    SDL_Rect* rect_p;
    TTF_Font* font_p;
    SDL_Color color;
} DrawableText;

void initializeDisplay(Display* display_p);
void destroyDisplay(Display* display_p);

DrawableRect* createDrect(Display* display_p, char* textrpath, int x, int y, int w, int h);
void draw(Display* display_p, DrawableRect* rect_p);
void destroyDrect(DrawableRect* drect_p);

void initDrawableText(Display* display_p, DrawableText* dtext_p, SDL_Rect* rect_p, char* text);
void drawText(Display* display_p, DrawableText* dtext_p);
void destroyDrawableText(DrawableText* dtext_p);
