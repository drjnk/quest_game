#include <stdlib.h>
#include <ncurses.h>
#include "sprite.h"
#include "player.h"

Player* loadPlayer(int y, int x, int color, size_t height, size_t width, const char* path) {
	Player* pl = malloc(sizeof(Player));
	pl->x = x;
	pl->y = y;
	pl->spr = loadSprite(height, width, color, path);
	return pl;
}

int drawFrameOfPlayer(Player* pl, int maxy, int maxx) {
	int ch = getch();
	if (ch == 'q') return -1;
	if (ch == 'w') --pl->y;
	if (ch == 's') ++pl->y;
	if (ch == 'a') --pl->x;
	if (ch == 'd') ++pl->x;

	if (pl->y < 0)						pl->y = 0;
	if (pl->x < 0)						pl->x = 0;
	if (pl->y > maxy - pl->spr->height)	pl->y = maxy - pl->spr->height;
	if (pl->x > maxx - pl->spr->width)	pl->x = maxx - pl->spr->width;

	drawSprite(pl->y, pl->x, pl->spr);

	return 0;
}

void destroyPlayer(Player* pl) {
	destroySprite(pl->spr);
	free(pl);
}
