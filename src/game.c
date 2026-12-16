#include <stdlib.h>
#include "dialog.h"
#include "entity.h"
#include "location.h"
#include "game.h"
#include "utils.h"

#define INTERACT_DIST 4

Game* loadGameResources() {
	Game* game = malloc(sizeof(Game));

	game->startRoom = loadLocation(7, "../sprites/startloc.ascii");

	Entity* rock = loadEntity(4, 7, 4, "../sprites/rock.ascii", 11, 37);
	rock->interact = dialogInteract;
	rock->dial = loadDialogFromConsts("DisclaimerColorGoAway",
			(const int[]){10, 5, 2, 4}, 4, 8, 37, 1);

	Entity* door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 70);
	door->interact = nextLocationInteract;

	addEntity(game->startRoom, door);
	addEntity(game->startRoom, rock);

	Location* cabinet = loadLocation(7, "../sprites/cabinet.ascii");
	Entity* board = loadEntity(5, 33, 2, "../sprites/board.ascii", -4, 12);
	board->interact = toggleInteract, board->dial =
		loadDialogFromConsts("Bloody and dirty", (const int[]){16}, 1, -4, 12, 7);
	Entity* table = loadEntity(3, 13, 3, "../sprites/table.ascii", 2, 65);
	table->dial = loadDialogFromConsts("Very messy", (const int[]){10}, 1, 3, 67, 7),
	table->interact = dialogInteract;
	Entity* mrp = loadEntity(5, 5, 2, "../sprites/mrp.ascii", -1, 69);
	Entity* laptop = loadEntity(3, 4, 2, "../sprites/laptop.ascii", 5, 30);
	laptop->interact = giveFlagInteract, laptop->dial = loadDialogFromConsts(
			"Flag", (const int[]){4}, 1, 5, 30, 7);

	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 2);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"Get flag", (const int[]){8}, 1, -5, 2, 7);

	addEntity(cabinet, door);
	addEntity(cabinet, board);
	addEntity(cabinet, mrp);
	addEntity(cabinet, table);
	addEntity(cabinet, laptop);

	Location* vahta = loadLocation(7, "../sprites/vahta.ascii");
	Entity* dean = loadEntity(5, 7, 1, "../sprites/dean.ascii", 3, 9);
	dean->interact = flagableDialogInteract, dean->dial = loadDialogFromConsts(
			"idkLarisa", (const int[]){3, 6}, 2, 1, 9, 1);
	Entity* skud = loadEntity(3, 6, 3, "../sprites/skud.ascii", 7, 60);
	skud->interact = giveFlagInteract, skud->dial = loadDialogFromConsts(
			"Felix", (const int[]){5}, 1, 4, 60, 3);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"Get flag", (const int[]){8}, 1, -5, 3, 7);
	addEntity(vahta, door);
	addEntity(vahta, dean);
	addEntity(vahta, skud);

	Location* department = loadLocation(7, "../sprites/department.ascii");
	Entity* larisa = loadEntity(5, 5, 1, "../sprites/larisa.ascii", 7, 60);
	larisa->interact = giveFlagInteract, larisa->dial = loadDialogFromConsts(
			"Felix", (const int[]){5}, 1, 3, 60, 1);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"Get flag", (const int[]){8}, 1, -5, 3, 7);
	addEntity(department, door);
	addEntity(department, larisa);

	Location* obsch = loadLocation(7, "../sprites/obsch.ascii");
	Entity* neighbour = loadEntity(5, 5, 4, "../sprites/neighbour.ascii", 7, 60);
	neighbour->interact = giveFlagInteract, neighbour->dial = loadDialogFromConsts(
			"Yes", (const int[]){3}, 1, 3, 60, 1);
	Entity* tr = loadEntity(2, 4, 1, "../sprites/tr.ascii", 20, 15);
	tr->interact = flagableDialogInteract, tr->dial = loadDialogFromConsts(
			"You can'tBlood", (const int[]){9, 5}, 2, 16, 15, 1);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlag2Interact, door->dial = loadDialogFromConsts(
			"Get flag", (const int[]){8}, 1, -5, 3, 7);
	addEntity(obsch, door);
	addEntity(obsch, neighbour);
	addEntity(obsch, tr);

	Location* final = loadLocation(7, "../sprites/cabinet.ascii");
	board = loadEntity(5, 33, 2, "../sprites/board.ascii", -4, 12);
	board->interact = toggleInteract, board->dial =
		loadDialogFromConsts("Bloody and dirty", (const int[]){16}, 1, -4, 12, 7);
	Entity* felix = loadEntity(5, 5, 2, "../sprites/felix.ascii", 3, 50);
	felix->interact = longFlagInteract, felix->dial = loadDialogFromConsts(
			"NoTr?Wth!Yes", (const int[]){2, 3, 4, 3}, 4, 0, 50, 2);
	table = loadEntity(3, 13, 3, "../sprites/table.ascii", 2, 65);
	table->dial = loadDialogFromConsts("Very messy", (const int[]){10}, 1, 3, 67, 7),
	table->interact = dialogInteract;
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagFinal, door->dial = loadDialogFromConsts(
			"Get flag", (const int[]){8}, 1, -5, 3, 7);
	addEntity(final, door);
	addEntity(final, board);
	addEntity(final, table);
	addEntity(final, felix);

	game->startRoom->next = cabinet;
	cabinet->next = vahta;
	vahta->next = department;
	department->next = obsch;
	obsch->next = final;

	game->startRoom = obsch;

	return game;
}

int dialogInteract(int y, int x, int py, int px, int flag) {
	return (dist(y, x, py, px) < INTERACT_DIST) ? DIALOG_NEXT : NOTHING;
}

int nextLocationInteract(int y, int x, int py, int px, int flag) {
	return (dist(y, x, py, px) < INTERACT_DIST) ? NEXT_LOCATION : NOTHING;
}

int toggleInteract(int y, int x, int py, int px, int flag) {
	return (dist(y, x, py, px) < INTERACT_DIST) ? DIALOG_TOGGLE : NOTHING;
}

int emptyInteraction(int y, int x, int py, int px, int flag) {
	return NOTHING;
}

int giveFlagInteract(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return (!flag) ? GIVE_FLAG : DIALOG_TOGGLE;
	} else {
		return NOTHING;
	}
}

int checkFlagInteract(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return flag ? NEXT_LOCATION : DIALOG_TOGGLE;
	} else {
		return NOTHING;
	}
}

int flagableDialogInteract(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return (flag == 1) ? CHANGE_DIALOG : DIALOG_TOGGLE;
	} else {
		return NOTHING;
	}
}

int checkFlag2Interact(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return (flag == 2) ? NEXT_LOCATION : DIALOG_TOGGLE;
	} else {
		return NOTHING;
	}
}

int checkFlagFinal(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return flag ? END_GAME : DIALOG_TOGGLE;
	} else {
		return NOTHING;
	}
}

int longFlagInteract(int y, int x, int py, int px, int flag) {
	if (dist(y, x, py, px) < INTERACT_DIST) {
		return LONG_FLAG;
	} else {
		return NOTHING;
	}
}
