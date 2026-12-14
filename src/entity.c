#include <stdlib.h>
#include "dialogue.h"
#include "entity.h"
#include "sprite.h"

Entity* loadEntity(int height, int width, int color, const char* path, int y, int x) {
	Entity* ent = malloc(sizeof(Entity));
	ent->spr = loadSprite(height, width, color, path), ent->y = y, ent->x = x;
	ent->dial = calloc(NULL, sizeof(Dialogue*));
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
