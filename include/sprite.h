#pragma once

#include <stddef.h>

typedef struct {
	size_t	width, height;
	char**	text;
	int		colorPair;
} Sprite;

Sprite*	loadSprite(const char* path, size_t width, size_t height, int colorPair);
void		drawSprite(Sprite* spr, size_t pos_x, size_t pos_y);
void	unloadSprite(Sprite* spr);
