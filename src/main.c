#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "sound.h"
#include "display.h"
#include "game.h"

const int PROJECTILE_DIRECTION_HORIZONTAL = 1;
const int PROJECTILE_DIRECTION_VERTICAL = 2;

int handleEvent(Rect* player_p, int* active_p);
Point getProjectileDirection(Rect* projectileRect_p, Rect* playerRect_p, int direction);

int main() {
    // GAME BEGINS - CREATE
    int score = 0;
    int exit = 0;
    int active = 0;
    int playerHp = 4;

    Display display;
    initializeDisplay(&display);

    Sound sound;
    initSound(&sound);

    Mix_PlayMusic(sound.music_p, -1);

    // Player data and image
    DrawableRect playerDrect = {
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 0, .y = 0 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "player.png")
    };
    // Target data and image
    DrawableRect targetDrect = {
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 250, .y = 250 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "victim.png")
    };
    Point targetDirection = randomDirection();
    // Bad target data and image
    DrawableRect badTargetDrect = {
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 350, .y = 350 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "bad_victim.png")
    };
    Point badTargetDirection = randomDirection();
    // Enemy data and image
    DrawableRect enemyDrect = {
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 450, .y = 450 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "enemy.png")
    };
    // Projectile data and image
    DrawableRect projectileDrect = {
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 450, .y = 450 },
            .siz_p = &(Size){ .w = 35, .h = 35 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "projectile.png")
    };
    Point projectileHorizontalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_HORIZONTAL);
    Point projectileVerticalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_VERTICAL);

    // Score drawable
    DrawableText scoreDtext;
    char scoreText[11];
    SDL_Rect scoreTextRect = {0, 0, 200, 50};

    sprintf(scoreText, "Score: %d", score);
    initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);

    // Game loop
    while(!exit) {
        const int oldScore = score;

        // UPDATE
        exit = handleEvent(playerDrect.rect_p, &active);

        // Update target
        move(targetDrect.rect_p, targetDirection, 2);
        if(!isInWin(targetDrect.rect_p)) {
            score = score - 1;
            randomPos(targetDrect.rect_p);
            Mix_PlayChannel(-1, sfxScoreDec_p, 0);
            targetDirection = randomDirection();
        }
        if(isColl(playerDrect.rect_p, targetDrect.rect_p) && active) {
            active = 0;
            randomPos(targetDrect.rect_p);
            score = score + 1;
            Mix_PlayChannel(-1, sfxScoreInc_p, 0);
        }

        // Update bad target
        move(badTargetDrect.rect_p, badTargetDirection, 2);
        if(!isInWin(badTargetDrect.rect_p)) {
            randomPos(badTargetDrect.rect_p);
            badTargetDirection = randomDirection();
        }
        if(isColl(playerDrect.rect_p, badTargetDrect.rect_p) && active) {
            active = 0;
            randomPos(badTargetDrect.rect_p);
            score = score - 1;
            Mix_PlayChannel(-1, sfxScoreDec_p, 0);
            targetDirection = randomDirection();
        }

        // UPDATE GUI
        if(oldScore != score) {
            destroyDrawableText(&scoreDtext);
            sprintf(scoreText, "Score: %d", score);
            initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);
        }

        // Update enemy
        const int ENEMY_SPEED = 1;
        if(enemyDrect.rect_p->pos_p->x < playerDrect.rect_p->pos_p->x) {
            move(enemyDrect.rect_p, MOVE_RIGHT, ENEMY_SPEED);
        } else {
            move(enemyDrect.rect_p, MOVE_LEFT, ENEMY_SPEED);
        }
        if(enemyDrect.rect_p->pos_p->y < playerDrect.rect_p->pos_p->y) {
            move(enemyDrect.rect_p, MOVE_DOWN, ENEMY_SPEED);
        } else {
            move(enemyDrect.rect_p, MOVE_UP, ENEMY_SPEED);
        }
        if(isColl(enemyDrect.rect_p, playerDrect.rect_p)) {
            exit = 1;
            // TODO: Make a Game Over screen
        }

        // Update projectile
        const int PROJECTILE_SPEED = 2;
        move(projectileDrect.rect_p, projectileHorizontalDirection, PROJECTILE_SPEED);
        move(projectileDrect.rect_p, projectileVerticalDirection, PROJECTILE_SPEED);
        if(isColl(projectileDrect.rect_p, playerDrect.rect_p)) {
            playerHp = playerHp - 1;
            if(playerHp <= 0) {
                exit = 1;
                // TODO: Make a Game Over screen
            }
            projectileDrect.rect_p->pos_p->x = enemyDrect.rect_p->pos_p->x;
            projectileDrect.rect_p->pos_p->y = enemyDrect.rect_p->pos_p->y;
            projectileHorizontalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_HORIZONTAL);
            projectileVerticalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_VERTICAL);
        }
        if(!isInWin(projectileDrect.rect_p)) {
            projectileDrect.rect_p->pos_p->x = enemyDrect.rect_p->pos_p->x;
            projectileDrect.rect_p->pos_p->y = enemyDrect.rect_p->pos_p->y;
            projectileHorizontalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_HORIZONTAL);
            projectileVerticalDirection = getProjectileDirection(projectileDrect.rect_p, playerDrect.rect_p, PROJECTILE_DIRECTION_VERTICAL);
        }

        // TODO: Make a seperate methdos for: update, draw and resetProjectileLocation

    	// RENDER
    	SDL_RenderClear(display.rendr_p);
        SDL_RenderCopy(display.rendr_p, display.backgr_p, NULL, NULL);
    	draw(&display, &playerDrect);
        draw(&display, &targetDrect);
        draw(&display, &badTargetDrect);
        draw(&display, &enemyDrect);
        draw(&display, &projectileDrect);
        drawText(&display, &scoreDtext);
    	SDL_RenderPresent(display.rendr_p);
    	SDL_Delay(16);
    }

    // GAME ENDS - DESTROY
    quitSound(&sound);
    destroyDrawableRect(&enemyDrect);
    destroyDrawableRect(&projectileDrect);
    destroyDrawableRect(&badTargetDrect);
    destroyDrawableText(&scoreDtext);
    destroyDrawableRect(&playerDrect);
    destroyDrawableRect(&targetDrect);
    destroyDisplay(&display);
    return 0;
}

int handleEvent(Rect* player_p, int* active_p) {
    SDL_Event event;
    SDL_PollEvent(&event);

    if(event.key.keysym.sym == SDLK_SPACE) {
        (*active_p) = (event.type == SDL_KEYDOWN);
    }

    const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);

    // Move Player
    if(currentKeyStates[SDL_SCANCODE_W]) { move(player_p, MOVE_UP, 5); }
    if(currentKeyStates[SDL_SCANCODE_A]) { move(player_p, MOVE_LEFT, 5); }
    if(currentKeyStates[SDL_SCANCODE_S]) { move(player_p, MOVE_DOWN, 5); }
    if(currentKeyStates[SDL_SCANCODE_D]) { move(player_p, MOVE_RIGHT, 5); }

    // Return status: If escape is pressed; return 1
    return event.key.keysym.sym == SDLK_ESCAPE && event.type == SDL_KEYDOWN;
}

Point getProjectileDirection(Rect* projectileRect_p, Rect* playerRect_p, int direction) {
    if(direction == PROJECTILE_DIRECTION_HORIZONTAL) {
        return projectileRect_p->pos_p->x < playerRect_p->pos_p->x ? MOVE_RIGHT : MOVE_LEFT;
    } else if (direction == PROJECTILE_DIRECTION_VERTICAL) {
        return projectileRect_p->pos_p->y < playerRect_p->pos_p->y ? MOVE_DOWN : MOVE_UP;
    }
}
