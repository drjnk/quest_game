#pragma once
#include "entity.h"
#include "sprite.h"
#include "player.h"

#define LOCATION_H	30
#define LOCATION_W	80

struct Location {
	Sprite*				spr;
	int**				tiles;
	Entity**			entities; // Entities are loadable manually
	size_t				entCounter;
	int					flag;
	struct Location*	next;
};
typedef struct Location Location;

int**		generateTileMap(Sprite* spr);
Location*	loadLocation(int color, const char* path);
int			drawLocation(int my, int mx, Location* loc);
int			addEntity(Location* loc, Entity* ent);
int			removeEntity(Location* loc, size_t entId);
Entity*		nearestEntity(Location* loc, Player* pl);
int			isTileAvailable(int** tiles, int y, int x);
void		destroyLocation(Location* loc);
