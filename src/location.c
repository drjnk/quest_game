#include <stdlib.h>
#include "location.h"
#include "sprite.h"
#include "utils.h"

Location* loadLocation(int color, const char* path) {
	Location* loc = malloc(sizeof(Location));
	EXPECT_PTR(
			!(loc->tiles = malloc(LOCATION_H * sizeof(int*))),
			"Failed to allocate memory for location's tiles");
	for (size_t i = 0; i < LOCATION_H; i++) {
		EXPECT_PTR(
				!(loc->tiles[i] = malloc(LOCATION_W * sizeof(int))),
				"Failed to allocate memory for location's tile line");
		if (i == 0 || i == LOCATION_H - 1) {
			for (size_t j = 0; j < LOCATION_W; j++)
				loc->tiles[i][j] = 0;
		} else {
			for (size_t j = 0; j < LOCATION_W; j++)
				loc->tiles[i][j] = (j == 0 || j == LOCATION_W - 1) ? 0 : 1;
		}
	}
	EXPECT_PTR(!loc, "Failed to allocate memory for location");
	EXPECT_PTR(
			!(loc->spr = loadSprite(LOCATION_H, LOCATION_W, color, path)),
			"Failed to load location sprite");
	return loc;
}

int	drawLocation(int my, int mx, Location* loc) {
	/*EXPECT(mx >= LOCATION_W + OFFSET_X && my >= LOCATION_H + OFFSET_Y,
			"Terminal size isn't enough to draw location");*/
	drawSprite(0, 0, loc->spr);
	return 0;
}

int	isTileAvailable(int** tiles, int y, int x) {
	if (x < 0 || y < 0 || x >= LOCATION_W || y >= LOCATION_H) return 0;
	return tiles[y][x];
}

void destroyLocation(Location* loc) {
	destroySprite(loc->spr);
	free(loc);
}
