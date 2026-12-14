#pragma once
#include "sprite.h"
#include "dialogue.h"

#define ENTITIES_MAX 3

typedef struct {
	Sprite*		spr;
	int			y, x;
	int			(*interact)(int, int);
	Dialogue*	dial;
} Entity;

typedef enum {
	NEXT_LOCATION,
	DIALOGUE_TOGGLE,
	DIALOGUE_NEXT,
} ENT_CODES;

Entity*	loadEntity(int height, int width, int color, const char* path, int y, int x);
int		drawEntity(Entity* ent);
void	destroyEntity(Entity* ent);
