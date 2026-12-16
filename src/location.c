#include <stdlib.h>
#include "location.h"
#include "sprite.h"
#include "entity.h"
#include "utils.h"

int** generateTileMap(Sprite* spr) {
	EXPECT_PTR(!spr, "Sprite is NULL");
	int** tiles = malloc(sizeof(int*) * spr->height);
	EXPECT_PTR(!tiles, "Failed to allocate memory for location's tiles");

	for (size_t i = 0; i < spr->height; i++) {
		EXPECT_PTR(
				!(tiles[i] = malloc(spr->width * sizeof(int))),
				"Failed to allocate memory for location's tile line");
		for (size_t j = 0; j < spr->width; j++) {
			if (spr->text[i][j] == '\n' || spr->text[i][j] == EOF) {
				continue;
			} else {
				tiles[i][j] = (spr->text[i][j] != ' ') ? 0 : 1;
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
	EXPECT_PTR(
			!(loc->entities = malloc(sizeof(Entity*) * ENTITIES_MAX)),
			"Failed to allocate memory for entities in location");
	loc->tiles = generateTileMap(loc->spr), loc->entCounter = 0,
		loc->flag = 0;
	return loc;
}

int	drawLocation(int my, int mx, Location* loc) {
	/*EXPECT(mx >= LOCATION_W + OFFSET_X && my >= LOCATION_H + OFFSET_Y,
			"Terminal size isn't enough to draw location");*/
	drawSprite(0, 0, loc->spr);
	return 0;
}

int addEntity(Location* loc, Entity* ent) {
	if (loc->entCounter >= ENTITIES_MAX) return -1;
	loc->entities[loc->entCounter++] = ent;

	if (ent->spr->height + ent->y - 1 < 0) return 0;

	int** map = generateTileMap(ent->spr);
	for (int i = 0; i < ent->spr->width; i++) {
		loc->tiles[ent->spr->height + ent->y - 1][i + ent->x] = map[ent->spr->height - 1][i];
	}
	free(map);
	return 0;
}

int removeEntity(Location* loc, size_t entId) {
	return -1; // TODO: implement
}

Entity*	nearestEntity(Location* loc, Player* pl) {
	Entity* result;
	int min_dist = 99999;
	for (size_t i = 0; i < loc->entCounter; i++) {
		int d = dist(loc->entities[i]->y + loc->entities[i]->spr->height - 1,
				loc->entities[i]->x + loc->entities[i]->spr->width / 2,
				pl->y + pl->spr->height - 1, pl->x + pl->spr->width / 2);
		if (d < min_dist) {
			min_dist = d;
			result = loc->entities[i];
		}
	}
	return result;
}

int	isTileAvailable(int** tiles, int y, int x) {
	if (x < 0 || y < 0 || x >= LOCATION_W || y >= LOCATION_H) return 0;
	return tiles[y][x];
}

void destroyLocation(Location* loc) {
	destroySprite(loc->spr);
	free(loc);
}
