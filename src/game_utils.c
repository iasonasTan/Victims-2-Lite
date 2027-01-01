#include "game_utils.h"

#include "display.h"
#include "game.h"

const int PROJECTILE_DIRECTION_HORIZONTAL = 1;
const int PROJECTILE_DIRECTION_VERTICAL = 2;

void resetTargetPos(DrawableRect* target_p, Point targetDirection) {
    do {
        randomPos(target_p->rect_p);
    } while(!isInValidQuadrant(target_p, targetDirection));
}

int isInValidQuadrant(DrawableRect* target_p, Point targetDirection) {
    return
        (target_p->rect_p->pos_p->x < WINDOW_WIDTH /2 && targetDirection.x ==  1) ||
        (target_p->rect_p->pos_p->x > WINDOW_WIDTH /2 && targetDirection.x == -1) ||
        (target_p->rect_p->pos_p->y < WINDOW_HEIGHT/2 && targetDirection.y ==  1) ||
        (target_p->rect_p->pos_p->y > WINDOW_HEIGHT/2 && targetDirection.y == -1) ;
}

Point getProjectileDirection(int direction, DrawableRect* projectileDrect_p, DrawableRect* playerDrect_p) {
    if(direction == PROJECTILE_DIRECTION_HORIZONTAL) {
        return projectileDrect_p->rect_p->pos_p->x < playerDrect_p->rect_p->pos_p->x ? MOVE_RIGHT : MOVE_LEFT;
    } else if (direction == PROJECTILE_DIRECTION_VERTICAL) {
        return projectileDrect_p->rect_p->pos_p->y < playerDrect_p->rect_p->pos_p->y ? MOVE_DOWN : MOVE_UP;
    }
    return (Point){0, 0};
}

void resetProjectileLocation(Point* projHorDir_p, Point* projVerDir_p, DrawableRect* projectileDrect_p, DrawableRect* enemyDrect_p, DrawableRect* playerDrect_p) {
    projectileDrect_p->rect_p->pos_p->x = enemyDrect_p->rect_p->pos_p->x;
    projectileDrect_p->rect_p->pos_p->y = enemyDrect_p->rect_p->pos_p->y;
    (*projHorDir_p) = getProjectileDirection(PROJECTILE_DIRECTION_HORIZONTAL, projectileDrect_p, playerDrect_p);
    (*projVerDir_p) = getProjectileDirection(PROJECTILE_DIRECTION_VERTICAL, projectileDrect_p, playerDrect_p);
}
