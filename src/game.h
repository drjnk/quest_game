#pragma once

#include "location.h"

typedef struct {
	Location* startRoom;
} Game;

Game*	loadGameResources();

int		emptyInteraction(int y, int x, int py, int px, int flag);
int		dialogInteract(int y, int x, int py, int px, int flag);
int		nextLocationInteract(int y, int x, int py, int px, int flag);
int		toggleInteract(int y, int x, int py, int px, int flag);
int		giveFlagInteract(int y, int x, int py, int px, int flag);
int		checkFlagInteract(int y, int x, int py, int px, int flag);
int		flagableDialogInteract(int y, int x, int py, int px, int flag);
int		checkFlag2Interact(int y, int x, int py, int px, int flag);
int		checkFlagFinal(int y, int x, int py, int px, int flag);
int		longFlagInteract(int y, int x, int py, int px, int flag);
