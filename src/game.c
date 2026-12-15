#include <math.h>
#include <stdlib.h>
#include "entity.h"
#include "location.h"
#include "game.h"

Game* loadGameResources() {
	Game* game = malloc(sizeof(Game));

	game->startRoom = loadLocation(7, "../sprites/loc0.ascii");
	Entity* rock = loadEntity(4, 7, 4, "../sprites/rock.ascii", 11, 37);
	rock->interact = rockInteract;
	rock->dial = loadDialogFromConsts("DisclaimerColorGoAway",
			(const int[]){10, 5, 2, 4}, 4, 8, 37, 1);
	addEntity(game->startRoom, rock);
	return game;
}

float dist(int y1, int x1, int y2, int x2) {
	return sqrt((y2 - y1) + (x2 - x1));
}

int rockInteract(int y, int x, int py, int px) {
	return (dist(y, x, py, px) <= 2) ? DIALOG_NEXT : NOTHING;
}

int doorInteract(int y, int x, int py, int px) {
	if (dist(y, x, py, px) <= 2)
		return NEXT_LOCATION;
}
