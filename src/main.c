#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "display.h"
#include "game.h"

int handleEvent(SDL_Event event, struct Rect* player);

int main() {
    // LOGIC
    struct Point playerPos = {.x = 0, .y = 0};
    struct Size playerSiz = {.w = 100, .h = 100};
    struct Rect playerRect = {.pos = &playerPos, .siz = &playerSiz};

    // DRAWING
    struct Display display;
    initializeDisplay(&display);

    struct DrawableRect playerDrect = {.rect = &playerRect, .textr = IMG_LoadTexture(display.rendr, "player.jpg")};

    int exit = 0;
    SDL_Event event;
    while(!exit) {
    	while(SDL_PollEvent(&event)) {
    	    if(event.type == SDL_KEYDOWN) {
                exit = handleEvent(event, &playerRect);
            }
    	}

    	// RENDER
    	SDL_RenderClear(display.rendr);
    	draw(&display, &playerDrect);
    	SDL_RenderPresent(display.rendr);
    	SDL_Delay(16);
    }

    destroyDrawableRect(&playerDrect);
    destroyDisplay(&display);
    return 0;
}

int handleEvent(SDL_Event event, struct Rect* player) {
    struct Point direction = MOVE_NONE;
    switch(event.key.keysym.sym) {
        case SDLK_w: direction = MOVE_UP;    break;
        case SDLK_a: direction = MOVE_LEFT;  break;
        case SDLK_s: direction = MOVE_DOWN;  break;
        case SDLK_d: direction = MOVE_RIGHT; break;
    }
    move(player, direction, 5);
    return event.key.keysym.sym == SDLK_ESCAPE; // If escape is pressed; return 1
}
