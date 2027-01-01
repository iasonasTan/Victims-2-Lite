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

Point projectileVerticalDirection;
Point projectileHorizontalDirection;

Point targetDirection;
Point badTargetDirection;

DrawableRect playerDrect;
DrawableRect targetDrect;
DrawableRect badTargetDrect;
DrawableRect enemyDrect;
DrawableRect projectileDrect;

int score = 0;
int active = 0;
int playerHp = 3;
int gameOver = 0;

// Score drawable
DrawableText scoreDtext;
char scoreText[11];
SDL_Rect scoreTextRect = {0, 0, 200, 50};

DrawableText gameOverDtext;
char gameOverText[11] = "Game Over!";
SDL_Rect gameOverTextRect;

Display display;
Sound sound;

int main() {
    // GAME BEGINS - CREATE
    int exit = 0;
    srand(time(NULL));

    initializeDisplay(&display);

    playerDrect = (DrawableRect){
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 0, .y = 0 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "player.png")
    };
    targetDrect = (DrawableRect){
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 250, .y = 250 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "victim.png")
    };
    targetDirection = randomDirection();
    badTargetDrect = (DrawableRect){
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 350, .y = 350 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "bad_victim.png")
    };
    badTargetDirection = randomDirection();
    enemyDrect = (DrawableRect){
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 450, .y = 450 },
            .siz_p = &(Size){ .w = 100, .h = 100 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "enemy.png")
    };
    projectileDrect = (DrawableRect){
        .rect_p = &(Rect){
            .pos_p = &(Point){ .x = 450, .y = 450 },
            .siz_p = &(Size){ .w = 35, .h = 35 }
        },
        .textr_p = IMG_LoadTexture(display.rendr_p, "projectile.png")
    };
    resetProjectileLocation();

    initSound(&sound);
    Mix_PlayMusic(sound.music_p, -1);

    sprintf(scoreText, "Score: %d", score);
    initDrawableText(&display, &scoreDtext, &scoreTextRect, scoreText);

    int w = WINDOW_WIDTH/3;
    int h = WINDOW_HEIGHT/6;
    gameOverTextRect = (SDL_Rect){WINDOW_WIDTH/2-w/2, WINDOW_HEIGHT/2-h/2, w, h};
    initDrawableText(&display, &gameOverDtext, &gameOverTextRect, gameOverText);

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
    int escapeState = 0;
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
        switch(event.type)
        {
            case SDL_QUIT:
            {
                return (1);
                break;
            }
            case SDL_KEYDOWN:
            {
                if(event.key.keysym.sym == SDLK_SPACE) 
                {   
                    active = 1;
                }
                if(event.key.keysym.sym == SDLK_ESCAPE) 
                {   
                    escapeState = 1;
                }

                break;
            }
            case SDL_KEYUP:
            {
                if(event.key.keysym.sym == SDLK_SPACE) 
                {   
                    active = 0;
                    printf("space key is up\n");
                }
                if(event.key.keysym.sym == SDLK_ESCAPE) 
                {   
                    escapeState = 0;
                }

                break;

            }

        }
    }
    const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);

    // Move Player
    if(currentKeyStates[SDL_SCANCODE_W]) { move(playerDrect.rect_p, MOVE_UP, 5); }
    if(currentKeyStates[SDL_SCANCODE_A]) { move(playerDrect.rect_p, MOVE_LEFT, 5); }
    if(currentKeyStates[SDL_SCANCODE_S]) { move(playerDrect.rect_p, MOVE_DOWN, 5); }
    if(currentKeyStates[SDL_SCANCODE_D]) { move(playerDrect.rect_p, MOVE_RIGHT, 5); }

    
    return (escapeState);
}

Point getProjectileDirection(int direction) {
    if(direction == PROJECTILE_DIRECTION_HORIZONTAL) {
        return projectileDrect.rect_p->pos_p->x < playerDrect.rect_p->pos_p->x ? MOVE_RIGHT : MOVE_LEFT;
    } else if (direction == PROJECTILE_DIRECTION_VERTICAL) {
        return projectileDrect.rect_p->pos_p->y < playerDrect.rect_p->pos_p->y ? MOVE_DOWN : MOVE_UP;
    }
}

void resetProjectileLocation() {
    projectileDrect.rect_p->pos_p->x = enemyDrect.rect_p->pos_p->x;
    projectileDrect.rect_p->pos_p->y = enemyDrect.rect_p->pos_p->y;
    projectileHorizontalDirection = getProjectileDirection(PROJECTILE_DIRECTION_HORIZONTAL);
    projectileVerticalDirection = getProjectileDirection(PROJECTILE_DIRECTION_VERTICAL);
}

int update() {
    const int oldScore = score;

    // UPDATE
    int exit = handleEvent();
    //printf("exit value%d\n", exit);

    if(gameOver) {
        return exit;
    }

    // Update target
    move(targetDrect.rect_p, targetDirection, 2);
    if(isOutOfWin(targetDrect.rect_p)) {
        score = score - 1;
        targetDirection = randomDirection();
        resetTargetPos(&targetDrect, targetDirection);
        Mix_PlayChannel(-1, sfxScoreDec_p, 0);
    }
    if(isColl(playerDrect.rect_p, targetDrect.rect_p) && active) {
        active = 0;
        score = score + 1;
        resetTargetPos(&targetDrect, targetDirection);
        Mix_PlayChannel(-1, sfxScoreInc_p, 0);
    }

    // Update bad target
    move(badTargetDrect.rect_p, badTargetDirection, 2);
    if(isOutOfWin(badTargetDrect.rect_p)) {
        badTargetDirection = randomDirection();
        resetTargetPos(&badTargetDrect, badTargetDirection);
    }
    if(isColl(playerDrect.rect_p, badTargetDrect.rect_p) && active) {
        active = 0;
        score = score - 1;
        targetDirection = randomDirection();
        resetTargetPos(&badTargetDrect, badTargetDirection);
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
        gameOver = 1;
    }

    // Update projectile
    const int PROJECTILE_SPEED = 2;
    move(projectileDrect.rect_p, projectileHorizontalDirection, PROJECTILE_SPEED);
    move(projectileDrect.rect_p, projectileVerticalDirection, PROJECTILE_SPEED);
    if(isColl(projectileDrect.rect_p, playerDrect.rect_p)) {
        playerHp = playerHp - 1;
        if(playerHp <= 0) {
            gameOver = 1;
        }
        resetProjectileLocation();
    }
    if(isOutOfWin(projectileDrect.rect_p)) {
        resetProjectileLocation();
    }

    return exit;
}

void render() {
    SDL_RenderClear(display.rendr_p);
    SDL_RenderCopy(display.rendr_p, display.backgr_p, NULL, NULL);
    if(!gameOver) {
       	draw(&display, &playerDrect);
        draw(&display, &targetDrect);
        draw(&display, &badTargetDrect);
        draw(&display, &enemyDrect);
        draw(&display, &projectileDrect);
        drawText(&display, &scoreDtext);
    } else {
        drawText(&display, &gameOverDtext);
    }
   	SDL_RenderPresent(display.rendr_p);
}

void destroy() {
    quitSound(&sound);
    destroyDrawableRect(&enemyDrect);
    destroyDrawableRect(&projectileDrect);
    destroyDrawableRect(&badTargetDrect);
    destroyDrawableText(&scoreDtext);
    destroyDrawableText(&gameOverDtext);
    destroyDrawableRect(&playerDrect);
    destroyDrawableRect(&targetDrect);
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
