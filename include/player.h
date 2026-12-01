#pragma once

#include "sprite.h"

typedef struct {
	size_t pos_x, pos_y;
	Sprite spr;
} Player;

int		processPlayer(Player* player);
