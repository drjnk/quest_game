#include <stdlib.h>
#include <ncurses.h>
#include "sprite.h"
#include "location.h"
#include "player.h"

Player* loadPlayer(int y, int x, int color, size_t height, size_t width, const char* path) {
	Player* pl = malloc(sizeof(Player));
	pl->x = x;
	pl->y = y;
	pl->spr = loadSprite(height, width, color, path);
	return pl;
}

int drawFrameOfPlayer(Player* pl, int** tiles, int maxy, int maxx, int ch) {
	int dy = 0, dx = 0;
	switch (ch) {
		case 'q': return -1;
		case 'w':
			--dy;
			break;
		case 's':
			++dy;
			break;
		case 'a':
			--dx;
			break;
		case 'd':
			++dx;
			break;
	}

	for (int i = 0; i < pl->spr->width; i++) {
		if (!isTileAvailable(tiles, pl->y + pl->spr->height + dy - 1, pl->x + i + dx)) goto draw;
	}

	pl->x += dx;
	pl->y += dy;

draw:
	drawSprite(pl->y, pl->x, pl->spr);

	return dx + dy;
}

void destroyPlayer(Player* pl) {
	destroySprite(pl->spr);
	free(pl);
}
