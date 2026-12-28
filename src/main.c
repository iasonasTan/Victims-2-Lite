#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "display.h"
#include "game.h"

int handleEvent(SDL_Event event, struct Rect* player);

int main() {
    // LOGIC
    int score = 0;

    struct Point playerPos = {.x = 0, .y = 0};
    struct Size playerSiz = {.w = 100, .h = 100};
    struct Rect playerRect = {.pos = &playerPos, .siz = &playerSiz};

    struct Point targetPos = {.x = 250, .y = 250};
    struct Size targetSiz = {.w = 70, .h = 70};
    struct Rect targetRect = {.pos = &targetPos, .siz = &targetSiz};

    // DRAWING
    struct Display display;
    initializeDisplay(&display);

    struct DrawableRect playerDrect = {
        .rect = &playerRect,
        .textr = IMG_LoadTexture(display.rendr, "player.jpg")
    };
    struct DrawableRect targetDrect = {
        .rect = &targetRect,
        .textr = IMG_LoadTexture(display.rendr, "target.png")
    };

    struct DrawableText scoreDtext;
    char scoreText[11];
    SDL_Rect scoreTextRect = {0, 0, 200, 50};
    sprintf(scoreText, "Score: %d", score);
    initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);

    int exit = 0;
    SDL_Event event;
    while(!exit) {
        // UPDATE
    	while(SDL_PollEvent(&event)) {
    	    if(event.type == SDL_KEYDOWN) {
                exit = handleEvent(event, &playerRect);
            }
    	}
        if(isColl(&playerRect, &targetRect)) {
            randomPos(&targetRect);
            score = score + 1;
            destroyDrawableText(&display, &scoreDtext);
            sprintf(scoreText, "Score: %d", score);
            initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);
        }

    	// RENDER
    	SDL_RenderClear(display.rendr);
    	draw(&display, &playerDrect);
        draw(&display, &targetDrect);
        drawText(&display, &scoreDtext);
    	SDL_RenderPresent(display.rendr);
    	SDL_Delay(16);
    }

    destroyDrawableText(&display, &scoreDtext);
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
