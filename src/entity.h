#pragma once
#include <ncurses.h>
#include "sprite.h"
#include "dialog.h"

#define ENTITIES_MAX 5

typedef struct {
	Sprite*		spr;
	int			y, x;
	int			(*interact)(int, int, int, int, int);
	Dialog*		dial;
} Entity;

enum {
	NOTHING,
	DIALOG_TOGGLE,
	DIALOG_NEXT,
	GIVE_FLAG,
	NEXT_LOCATION,
	INCREMENT_FLAG,
	CHANGE_DIALOG,
	LONG_FLAG,
	END_GAME
};

Entity*	loadEntity(int height, int width, int color, const char* path, int y, int x);
int		drawEntity(Entity* ent);
void	destroyEntity(Entity* ent);
