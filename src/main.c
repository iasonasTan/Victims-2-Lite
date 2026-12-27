#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "display.h"
#include "game.h"

int main() {
    struct Point playerPos = {.x = 0, .y = 0};
    struct Size playerSiz = {.w = 100, .h = 100};
    struct Rect playerRect = {.pos = &playerPos, .siz = &playerSiz};

    struct Display display;
    initializeDisplay(&display);

    struct DrawableRect playerDrect = {.rect = &playerRect, .textr = IMG_LoadTexture(display.rendr, "player.jpg")};

    int exit = 0;
    SDL_Event event;
    while(!exit) {
	while(SDL_PollEvent(&event)) {
	    if(event.type == SDL_KEYDOWN) {
			if(event.key.keysym.sym == SDLK_ESCAPE) { exit = 1; }
			if(event.key.keysym.sym == SDLK_w) { move(&playerRect, MOVE_UP, 5); }
			if(event.key.keysym.sym == SDLK_a) { move(&playerRect, MOVE_LEFT, 5); }
			if(event.key.keysym.sym == SDLK_s) { move(&playerRect, MOVE_DOWN, 5); }
			if(event.key.keysym.sym == SDLK_d) { move(&playerRect, MOVE_RIGHT, 5); }
		}
	}
	SDL_RenderClear(display.rendr);
	draw(&display, &playerDrect);
	SDL_RenderPresent(display.rendr);
	SDL_Delay(16);
    }

    destroyDrawableRect(&playerDrect);
    destroyDisplay(&display);
    return 0;
}
