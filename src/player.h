#pragma once
#include "sprite.h"

typedef struct {
	Sprite*	spr;
	int		x, y;
} Player;

Player*	loadPlayer(int y, int x, int color, size_t height, size_t width, const char* path);
int		drawFrameOfPlayer(Player* pl, int maxy, int maxx);
void	destroyPlayer(Player* pl);
