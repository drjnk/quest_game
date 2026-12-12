#pragma once
#include "sprite.h"

#define ENTITIES_MAX 3

typedef struct {
	Sprite* spr;
	int y, x;
	int (*interact)(int, int);
} Entity;

Entity*	loadEntity(int height, int width, int color, const char* path, int y, int x);
int		drawEntity(Entity* ent);
void	destroyEntity(Entity* ent);
