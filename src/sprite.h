#ifndef SPRITE_H
#define SPRITE_H
#include <stddef.h>

typedef struct {
	size_t width;
	size_t height;
	char** text;
	int color;
} Sprite;

Sprite*	loadSprite(size_t width, size_t height, int color, const char* path);
void	drawSprite(int x, int y, Sprite* spr);
#endif
