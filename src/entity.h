#pragma once
#include "sprite.h"
#include "dialog.h"

#define ENTITIES_MAX 3

typedef struct {
	Sprite*		spr;
	int			y, x;
	int			(*interact)(int, int, int, int);
	Dialog*	dial;
} Entity;

typedef enum {
	NEXT_LOCATION,
	DIALOG_TOGGLE,
	DIALOG_NEXT,
	NOTHING,
} ENT_CODES;

Entity*	loadEntity(int height, int width, int color, const char* path, int y, int x);
int		drawEntity(Entity* ent);
void	destroyEntity(Entity* ent);
