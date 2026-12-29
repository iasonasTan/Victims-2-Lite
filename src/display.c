#include "display.h"

#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

int WINDOW_WIDTH;
int WINDOW_HEIGHT;

static void loadWinProp(char* filename) {
    FILE* file_p = fopen(filename, "r");
    char line[12];

    // The first line contains the width of the window
    fgets(line, 12, file_p);
    WINDOW_WIDTH = atoi(line);

    // The first line contains the height of the window
    fgets(line, 12, file_p);
    WINDOW_HEIGHT = atoi(line);

    fclose(file_p);
}

void initializeDisplay(Display* display_p) {
    loadWinProp("winsiz.prop");
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();
    display_p->win_p = SDL_CreateWindow(WINDOW_TITLE, WINDOW_X, WINDOW_Y, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    display_p->rendr_p = SDL_CreateRenderer(display_p->win_p, -1, 0);
    display_p->backgr_p = IMG_LoadTexture(display_p->rendr_p, "background.png");
}

void destroyDisplay(Display* display_p) {
    SDL_DestroyTexture(display_p->backgr_p);
    SDL_DestroyRenderer(display_p->rendr_p);
    SDL_DestroyWindow(display_p->win_p);

    IMG_Quit();
    SDL_Quit();
    TTF_Quit();
}

void draw(Display* display_p, DrawableRect* drect_p) {
    const SDL_Rect sdlrect = {
        .x=drect_p->rect_p->pos_p->x,
        .y=drect_p->rect_p->pos_p->y,
        .w=drect_p->rect_p->siz_p->w,
        .h=drect_p->rect_p->siz_p->h
    };
    SDL_RenderCopy(display_p->rendr_p, drect_p->textr_p, NULL, &sdlrect);
}

void destroyDrawableRect(DrawableRect* drect_p) {
    SDL_DestroyTexture(drect_p->textr_p);
}

void initDrawableText(Display* display_p, DrawableText* dtext_p, SDL_Rect* rect_p, char* text) {
    dtext_p->font_p = TTF_OpenFont("noto_serif_display_light.ttf", 24);
    dtext_p->text_p = text;
    dtext_p->rect_p = rect_p;
    dtext_p->color = (SDL_Color){255, 255, 255, 255};
    dtext_p->surfaceMessage_p = TTF_RenderText_Solid(dtext_p->font_p, dtext_p->text_p, dtext_p->color);
    dtext_p->message_p = SDL_CreateTextureFromSurface(display_p->rendr_p, dtext_p->surfaceMessage_p);
}

void drawText(Display* display_p, DrawableText* dtext_p) {
    SDL_RenderCopy(display_p->rendr_p, dtext_p->message_p, NULL, dtext_p->rect_p);
}

void destroyDrawableText(DrawableText* dtext_p) {
    SDL_FreeSurface(dtext_p->surfaceMessage_p);
    SDL_DestroyTexture(dtext_p->message_p);
    TTF_CloseFont(dtext_p->font_p);
}
