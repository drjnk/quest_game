#pragma once
#include "location.h"
#include "sprite.h"
#include "dialog.h"
#include "player.h"

#define FRAME_MS 33

typedef struct {
	Player*		pl;
	Location*	loc;
	Dialog*		dial;
} ScreenMan;

long	startScreen(ScreenMan* man);
int		drawScreenFrame(ScreenMan* man, long start);
void	destroyScreenMan(ScreenMan man);
