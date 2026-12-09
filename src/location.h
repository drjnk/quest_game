#pragma once
#include "sprite.h"

#define LOCATION_H	80
#define LOCATION_W	30

struct Location {
	Sprite*				spr;
	struct Location*	next;
};
typedef struct Location Location;

Location*	loadLocation(int color, const char* path);
int			drawLocation(int my, int mx, Location* loc);
void		destroyLocation(Location* loc);
