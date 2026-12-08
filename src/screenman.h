#pragma once
#include "sprite.h"
#include "player.h"

typedef struct {
	Player* pl;
	int max_x, max_y;
} ScreenMan;

long	startScreen();
int		drawScreenFrame(ScreenMan* man, long start);
void	destroyScreenMan(ScreenMan man);
