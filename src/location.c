#include <stdlib.h>
#include "location.h"
#include "sprite.h"
#include "utils.h"

Location*	loadLocation(int color, const char* path) {
	Location* loc = malloc(sizeof(Location));
	EXPECT_PTR(!loc, "Failed to allocate memory for location");
	EXPECT_PTR(
			!(loc->spr = loadSprite(LOCATION_H, LOCATION_W, color, path)),
			"Failed to load location sprite");
	return loc;
}

int			drawLocation(int my, int mx, Location* loc) {
	EXPECT(mx >= LOCATION_W && my >= LOCATION_H,
			"Terminal size isn't enough to draw location");
	drawSprite(5, 5, loc->spr);
	return 0;
}

void		destroyLocation(Location* loc) {
	destroySprite(loc->spr);
	free(loc);
}
