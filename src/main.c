#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "display.h"
#include "game.h"

int handleEvent(struct Rect* player);

int main() {
    // GAME BEGINS - CREATE
    int score = 0;
    int exit = 0;

    struct Display display;
    initializeDisplay(&display);

    // Player data and image
    struct DrawableRect playerDrect = {
        .rect = &(struct Rect){
            .pos = &(struct Point){ .x = 0, .y = 0 },
            .siz = &(struct Size){ .w = 100, .h = 100 }
        },
        .textr = IMG_LoadTexture(display.rendr, "player.png")
    };
    // Target data and image
    struct DrawableRect targetDrect = {
        .rect = &(struct Rect){
            .pos = &(struct Point){ .x = 250, .y = 250 },
            .siz = &(struct Size){ .w = 100, .h = 100 }
        },
        .textr = IMG_LoadTexture(display.rendr, "victim.png")
    };

    // Score drawable
    struct DrawableText scoreDtext;
    char scoreText[11];
    SDL_Rect scoreTextRect = {0, 0, 200, 50};
    sprintf(scoreText, "Score: %d", score);
    initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);

    // Game loop
    while(!exit) {
        // UPDATE
        exit = handleEvent(playerDrect.rect);
        if(isColl(playerDrect.rect, targetDrect.rect)) {
            randomPos(targetDrect.rect);
            score = score + 1;
            destroyDrawableText(&display, &scoreDtext);
            sprintf(scoreText, "Score: %d", score);
            initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);
        }

    	// RENDER
    	SDL_RenderClear(display.rendr);
        SDL_RenderCopy(display.rendr, display.backgr, NULL, NULL);
    	draw(&display, &playerDrect);
        draw(&display, &targetDrect);
        drawText(&display, &scoreDtext);
    	SDL_RenderPresent(display.rendr);
    	SDL_Delay(16);
    }

    // GAME ENDS - DESTROY
    destroyDrawableText(&display, &scoreDtext);
    destroyDrawableRect(&playerDrect);
    destroyDrawableRect(&targetDrect);
    destroyDisplay(&display);
    return 0;
}

int handleEvent(struct Rect* player) {
    SDL_Event event;
    SDL_PollEvent(&event);

    const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);

    // Move Player
    if(currentKeyStates[SDL_SCANCODE_W]) { move(player, MOVE_UP, 5); }
    if(currentKeyStates[SDL_SCANCODE_A]) { move(player, MOVE_LEFT, 5); }
    if(currentKeyStates[SDL_SCANCODE_S]) { move(player, MOVE_DOWN, 5); }
    if(currentKeyStates[SDL_SCANCODE_D]) { move(player, MOVE_RIGHT, 5); }

    // Return status: If escape is pressed; return 1
    return event.key.keysym.sym == SDLK_ESCAPE && event.type == SDL_KEYDOWN;
}
