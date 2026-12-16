#include <stdlib.h>
#include "dialog.h"
#include "entity.h"
#include "sprite.h"
#include "game.h"

Entity* loadEntity(int height, int width, int color, const char* path, int y, int x) {
	Entity* ent = malloc(sizeof(Entity));
	ent->spr = loadSprite(height, width, color, path), ent->y = y, ent->x = x;
	ent->dial = malloc(sizeof(Dialog));
	ent->dial = setEmptyDialog(), ent->interact = emptyInteraction;
	return ent;
}

int	drawEntity(Entity* ent) {
	drawSprite(ent->y, ent->x, ent->spr);
	return 0;
}

void destroyEntity(Entity* ent) {
	destroySprite(ent->spr);
	free(ent);
}
