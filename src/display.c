#include "display.h"

#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "game.h"

void draw(struct Display* display, struct DrawableRect* drect) {
    const SDL_Rect sdlrect = {.x=drect->rect->pos->x, .y=drect->rect->pos->y, .w=drect->rect->siz->w, .h=drect->rect->siz->h};
    SDL_RenderCopy(display->rendr, drect->textr, NULL, &sdlrect);
}

void initializeDisplay(struct Display* display) {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG);
    display->win = SDL_CreateWindow(WINDOW_TITLE, WINDOW_X, WINDOW_Y, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    display->rendr = SDL_CreateRenderer(display->win, -1, 0);
}

void destroyDisplay(struct Display* display) {
    SDL_DestroyRenderer(display->rendr);
    SDL_DestroyWindow(display->win);

    IMG_Quit();
    SDL_Quit();
}


void destroyDrawableRect(struct DrawableRect* drect) {
    SDL_DestroyTexture(drect->textr);
}
