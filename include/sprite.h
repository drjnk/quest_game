#include <stddef.h>

#pragma once

typedef struct {
	size_t	pos_x, pos_y;
	size_t	size_x, size_y;
	char**	text;
} Sprite;

Sprite	createSprite(const char* path, size_t size_x, size_t size_y);
void	unloadSprite(Sprite* spr);
