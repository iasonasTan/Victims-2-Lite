#include "display.h"

#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

void draw(struct Display* display, struct DrawableRect* drect) {
    const SDL_Rect sdlrect = {.x=drect->rect->pos->x, .y=drect->rect->pos->y, .w=drect->rect->siz->w, .h=drect->rect->siz->h};
    SDL_RenderCopy(display->rendr, drect->textr, NULL, &sdlrect);
}

void initializeDisplay(struct Display* display) {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();
    display->win = SDL_CreateWindow(WINDOW_TITLE, WINDOW_X, WINDOW_Y, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    display->rendr = SDL_CreateRenderer(display->win, -1, 0);
    display->backgr = IMG_LoadTexture(display->rendr, "background.png");
}

void destroyDisplay(struct Display* display) {
    SDL_DestroyTexture(display->backgr);
    SDL_DestroyRenderer(display->rendr);
    SDL_DestroyWindow(display->win);

    IMG_Quit();
    SDL_Quit();
    TTF_Quit();
}

void destroyDrawableRect(struct DrawableRect* drect) {
    SDL_DestroyTexture(drect->textr);
}

void initDrawableText(struct Display* display, struct DrawableText* dtext, SDL_Rect* rect, char* text) {
    dtext->font = TTF_OpenFont("noto_serif_display_light.ttf", 24);
    dtext->text = text;
    dtext->rect = rect;
    dtext->color = (SDL_Color){255, 255, 255, 255};
    dtext->surfaceMessage = TTF_RenderText_Solid(dtext->font, dtext->text, dtext->color);
    dtext->message = SDL_CreateTextureFromSurface(display->rendr, dtext->surfaceMessage);
}

void drawText(struct Display* display, struct DrawableText* dtext) {
    SDL_RenderCopy(display->rendr, dtext->message, NULL, dtext->rect);
}

void destroyDrawableText(struct Display* display, struct DrawableText* dtext) {
    SDL_FreeSurface(dtext->surfaceMessage);
    SDL_DestroyTexture(dtext->message);
    TTF_CloseFont(dtext->font);
}
