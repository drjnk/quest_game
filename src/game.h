#pragma once

#include "location.h"

typedef struct {
	Location* startRoom;
} Game;

Game*	loadGameResources();

int		rockInteract(int y, int x, int py, int px);
int		doorInteract(int y, int x, int py, int px);
