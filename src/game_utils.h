#pragma once

#include "display.h"
#include "game.h"

extern const int PROJECTILE_DIRECTION_HORIZONTAL;
extern const int PROJECTILE_DIRECTION_VERTICAL;

void resetTargetPos(DrawableRect* target_p, Point targetDirection);

int isInValidQuadrant(DrawableRect* target_p, Point targetDirection);

Point getProjectileDirection(int direction, DrawableRect* projectileDrect_p, DrawableRect* playerDrect_p);

void resetProjectileLocation(Point* projHorDir_p, Point* projVerDir_p, DrawableRect* projectileDrect_p, DrawableRect* enemyDrect_p, DrawableRect* playerDrect_p);
