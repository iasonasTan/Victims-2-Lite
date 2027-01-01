#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "sound.h"
#include "display.h"
#include "game.h"

const int PROJECTILE_DIRECTION_HORIZONTAL = 1;
const int PROJECTILE_DIRECTION_VERTICAL = 2;

int handleEvent();
Point getProjectileDirection(int direction);
void resetProjectileLocation();
void render();
int update();
void destroy();
int isInValidQuadrant(DrawableRect* target_p, Point targetDirection);
void resetTargetPos(DrawableRect* target_p, Point targetDirection);
void gameOver();

Point projectileVerticalDirection;
Point projectileHorizontalDirection;

Point targetDirection;
Point badTargetDirection;

DrawableRect* playerDrect_p;
DrawableRect* targetDrect_p;
DrawableRect* badTargetDrect_p;
DrawableRect* enemyDrect_p;
DrawableRect* projectileDrect_p;

int score = 0;
int active = 0;
int playerHp = 3;
int isGameOver = 0;

// Score drawable
DrawableText scoreDtext;
char scoreText[11];
SDL_Rect scoreTextRect = {0, 0, 200, 50};

DrawableText gameOverDtext;
char gameOverText[22];
SDL_Rect gameOverTextRect;

DrawableText gameOverDtext2;
char gameOverText2[] = "Press escape.";
SDL_Rect gameOverText2Rect;

Display display;
Sound sound;

int main() {
    // GAME BEGINS - CREATE
    int exit = 0;
    srand(time(NULL));

    initializeDisplay(&display);

    playerDrect_p = createDrect(&display, "player.png", 0, 0, 100, 100);
    targetDrect_p = createDrect(&display, "victim.png", 250, 250, 100, 100);
    targetDirection = randomDirection();
    badTargetDrect_p = createDrect(&display, "bad_victim.png", 350, 350, 100, 100);
    badTargetDirection = randomDirection();
    enemyDrect_p = createDrect(&display, "enemy.png", 450, 450, 100, 100);
    projectileDrect_p = createDrect(&display, "projectile.png", 450, 450, 35, 35);
    resetProjectileLocation();

    initSound(&sound);
    Mix_PlayMusic(sound.music_p, -1);

    sprintf(scoreText, "Score: %d", score);
    initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);

    int w = WINDOW_WIDTH/2;
    int h = WINDOW_HEIGHT/6;
    gameOverTextRect = (SDL_Rect){WINDOW_WIDTH/2-w/2, WINDOW_HEIGHT/2-h/2, w, h};

    gameOverText2Rect = (SDL_Rect){gameOverTextRect.x, gameOverTextRect.y+gameOverTextRect.h, w, h};
    initDrawableText(&display, &gameOverDtext2, &gameOverText2Rect, gameOverText2);

    // Game loop
    while(!exit) {
        exit = update();
    	render();
    	SDL_Delay(16);
    }

    // GAME ENDS - DESTROY
    destroy();
    return 0;
}

int handleEvent() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_KEYDOWN) {
            active = (event.key.keysym.sym == SDLK_SPACE);
            if(event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                return 1;
            }
        } else if(event.type == SDL_WINDOWEVENT_CLOSE || event.type == SDL_QUIT) {
            return 1;
        }
    }

    const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);

    // Move Player
    if(currentKeyStates[SDL_SCANCODE_W]) { move(playerDrect_p->rect_p, MOVE_UP, 5); }
    if(currentKeyStates[SDL_SCANCODE_A]) { move(playerDrect_p->rect_p, MOVE_LEFT, 5); }
    if(currentKeyStates[SDL_SCANCODE_S]) { move(playerDrect_p->rect_p, MOVE_DOWN, 5); }
    if(currentKeyStates[SDL_SCANCODE_D]) { move(playerDrect_p->rect_p, MOVE_RIGHT, 5); }

    // Return status: If escape is pressed; return 1
    return 0;
}

Point getProjectileDirection(int direction) {
    if(direction == PROJECTILE_DIRECTION_HORIZONTAL) {
        return projectileDrect_p->rect_p->pos_p->x < playerDrect_p->rect_p->pos_p->x ? MOVE_RIGHT : MOVE_LEFT;
    } else if (direction == PROJECTILE_DIRECTION_VERTICAL) {
        return projectileDrect_p->rect_p->pos_p->y < playerDrect_p->rect_p->pos_p->y ? MOVE_DOWN : MOVE_UP;
    }
}

void resetProjectileLocation() {
    projectileDrect_p->rect_p->pos_p->x = enemyDrect_p->rect_p->pos_p->x;
    projectileDrect_p->rect_p->pos_p->y = enemyDrect_p->rect_p->pos_p->y;
    projectileHorizontalDirection = getProjectileDirection(PROJECTILE_DIRECTION_HORIZONTAL);
    projectileVerticalDirection = getProjectileDirection(PROJECTILE_DIRECTION_VERTICAL);
}

int update() {
    const int oldScore = score;

    // UPDATE
    int exit = handleEvent();

    if(isGameOver) {
        return exit;
    }

    // Update target
    move(targetDrect_p->rect_p, targetDirection, 2);
    if(isOutOfWin(targetDrect_p->rect_p)) {
        score = score - 1;
        targetDirection = randomDirection();
        resetTargetPos(targetDrect_p, targetDirection);
        Mix_PlayChannel(-1, sfxScoreDec_p, 0);
    }
    if(isColl(playerDrect_p->rect_p, targetDrect_p->rect_p) && active) {
        active = 0;
        score = score + 1;
        resetTargetPos(targetDrect_p, targetDirection);
        Mix_PlayChannel(-1, sfxScoreInc_p, 0);
    }

    // Update bad target
    move(badTargetDrect_p->rect_p, badTargetDirection, 2);
    if(isOutOfWin(badTargetDrect_p->rect_p)) {
        badTargetDirection = randomDirection();
        resetTargetPos(badTargetDrect_p, badTargetDirection);
    }
    if(isColl(playerDrect_p->rect_p, badTargetDrect_p->rect_p) && active) {
        active = 0;
        score = score - 1;
        targetDirection = randomDirection();
        resetTargetPos(badTargetDrect_p, badTargetDirection);
        Mix_PlayChannel(-1, sfxScoreDec_p, 0);
    }

    // UPDATE GUI
    if(oldScore != score) {
        destroyDrawableText(&scoreDtext);
        sprintf(scoreText, "Score: %d", score);
        initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);
    }

    // Update enemy
    const int ENEMY_SPEED = 1;
    if(enemyDrect_p->rect_p->pos_p->x < playerDrect_p->rect_p->pos_p->x) {
        move(enemyDrect_p->rect_p, MOVE_RIGHT, ENEMY_SPEED);
    } else {
        move(enemyDrect_p->rect_p, MOVE_LEFT, ENEMY_SPEED);
    }
    if(enemyDrect_p->rect_p->pos_p->y < playerDrect_p->rect_p->pos_p->y) {
        move(enemyDrect_p->rect_p, MOVE_DOWN, ENEMY_SPEED);
    } else {
        move(enemyDrect_p->rect_p, MOVE_UP, ENEMY_SPEED);
    }
    if(isColl(enemyDrect_p->rect_p, playerDrect_p->rect_p)) {
        gameOver();
    }

    // Update projectile
    const int PROJECTILE_SPEED = 2;
    move(projectileDrect_p->rect_p, projectileHorizontalDirection, PROJECTILE_SPEED);
    move(projectileDrect_p->rect_p, projectileVerticalDirection, PROJECTILE_SPEED);
    if(isColl(projectileDrect_p->rect_p, playerDrect_p->rect_p)) {
        playerHp = playerHp - 1;
        if(playerHp <= 0) {
            gameOver();
        }
        resetProjectileLocation();
    }
    if(isOutOfWin(projectileDrect_p->rect_p)) {
        resetProjectileLocation();
    }

    return exit;
}

void render() {
    SDL_RenderClear(display.rendr_p);
    SDL_RenderCopy(display.rendr_p, display.backgr_p, NULL, NULL);
    if(!isGameOver) {
       	draw(&display, playerDrect_p);
        draw(&display, targetDrect_p);
        draw(&display, badTargetDrect_p);
        draw(&display, enemyDrect_p);
        draw(&display, projectileDrect_p);
        drawText(&display, &scoreDtext);
    } else {
        drawText(&display, &gameOverDtext);
        drawText(&display, &gameOverDtext2);
    }
   	SDL_RenderPresent(display.rendr_p);
}

void destroy() {
    quitSound(&sound);
    destroyDrect(enemyDrect_p);
    destroyDrect(projectileDrect_p);
    destroyDrect(badTargetDrect_p);
    destroyDrawableText(&scoreDtext);
    destroyDrawableText(&gameOverDtext);
    destroyDrect(playerDrect_p);
    destroyDrect(targetDrect_p);
    destroyDisplay(&display);
}

void resetTargetPos(DrawableRect* target_p, Point targetDirection) {
    do {
        randomPos(target_p->rect_p);
    } while(!isInValidQuadrant(target_p, targetDirection));
}

int isInValidQuadrant(DrawableRect* target_p, Point targetDirection) {
    return
        target_p->rect_p->pos_p->x < WINDOW_WIDTH /2 && targetDirection.x ==  1 ||
        target_p->rect_p->pos_p->x > WINDOW_WIDTH /2 && targetDirection.x == -1 ||
        target_p->rect_p->pos_p->y < WINDOW_HEIGHT/2 && targetDirection.y ==  1 ||
        target_p->rect_p->pos_p->y > WINDOW_HEIGHT/2 && targetDirection.y == -1 ;
}

void gameOver() {
    isGameOver = 1;
    sprintf(gameOverText, "Game Over! Score: %d", score);
    initDrawableText(&display, &gameOverDtext, &gameOverTextRect, gameOverText);
}
