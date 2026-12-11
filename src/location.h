#pragma once
#include "sprite.h"

#define LOCATION_H	30
#define LOCATION_W	80

struct Location {
	Sprite*				spr;
	int**				tiles;
	struct Location*	next;
};
typedef struct Location Location;

int**		generateTileMap(Sprite* spr, int height, int width);
Location*	loadLocation(int color, const char* path);
int			drawLocation(int my, int mx, Location* loc);
int			isTileAvailable(int** tiles, int y, int x);
void		destroyLocation(Location* loc);
