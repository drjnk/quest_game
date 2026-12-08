#pragma once
#include <stddef.h>

typedef struct {
	size_t width;
	size_t height;
	char** text;
	int color;
} Sprite;

Sprite*	loadSprite(size_t height, size_t width, int color, const char* path);
void	drawSprite(int y, int x, Sprite* spr);
void	destroySprite(Sprite* spr);
