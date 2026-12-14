#pragma once
#include "location.h"
#include "sprite.h"
#include "player.h"

typedef struct {
	Player*		pl;
	Location*	loc;
	int			dial;
} ScreenMan;

long	startScreen();
int		drawScreenFrame(ScreenMan* man, long start);
void	destroyScreenMan(ScreenMan man);
