#include <stdlib.h>
#include "location.h"
#include "sprite.h"
#include "utils.h"

int** generateTileMap(Sprite* spr, int height, int width) {
	int** tiles = malloc(sizeof(int*) * height);
	EXPECT_PTR(!tiles, "Failed to allocate memory for location's tiles");

	for (size_t i = 0; i < height; i++) {
		EXPECT_PTR(
				!(tiles[i] = malloc(width * sizeof(int))),
				"Failed to allocate memory for location's tile line");
		for (size_t j = 0; j < width; j++) {
			if (spr->text[i][j] == '\n' || spr->text[i][j] == EOF) {
				continue;
			} else if (spr->text[i][j] != ' ') {
				tiles[i][j] = 0;
			} else {
				tiles[i][j] = 1;
			}
		}
	}
	return tiles;
}

Location* loadLocation(int color, const char* path) {
	Location* loc = malloc(sizeof(Location));
	EXPECT_PTR(!loc, "Failed to allocate memory for location");
	EXPECT_PTR(
			!(loc->spr = loadSprite(LOCATION_H, LOCATION_W, color, path)),
			"Failed to load location sprite");
	loc->tiles = generateTileMap(loc->spr, LOCATION_H, LOCATION_W);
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
