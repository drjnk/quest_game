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
	rock->dial = loadDialogFromConsts("Bce coB/7aDeHu9 CJly4auHblB3auMoDeucTByuTe c Ll,BeTHblMCopu 3a TpaHcJluT",
			(const int[]){26, 29, 17}, 3, 8, 37, 1);

	Entity* door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 70);
	door->interact = nextLocationInteract;

	addEntity(game->startRoom, door);
	addEntity(game->startRoom, rock);

	Location* cabinet = loadLocation(7, "../sprites/cabinet.ascii");
	Entity* board = loadEntity(5, 33, 2, "../sprites/board.ascii", -4, 12);
	board->interact = toggleInteract, board->dial =
		loadDialogFromConsts("B rp93u u B KpoBu", (const int[]){17}, 1, -4, 12, 7);
	Entity* table = loadEntity(3, 13, 3, "../sprites/table.ascii", 2, 65);
	table->dial = loadDialogFromConsts("O4eHb rP93Ho", (const int[]){12}, 1, 3, 67, 7),
	table->interact = dialogInteract;
	Entity* mrp = loadEntity(5, 5, 2, "../sprites/mrp.ascii", -1, 69);
	Entity* laptop = loadEntity(3, 4, 2, "../sprites/laptop.ascii", 5, 30);
	laptop->interact = giveFlagInteract, laptop->dial = loadDialogFromConsts(
			"Yc/7eBaEMoCTb ZVO-12-26", (const int[]){23}, 1, 5, 30, 7);

	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 2);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"PaHo yxoDuTb", (const int[]){12}, 1, -5, 2, 7);

	addEntity(cabinet, door);
	addEntity(cabinet, board);
	addEntity(cabinet, mrp);
	addEntity(cabinet, table);
	addEntity(cabinet, laptop);

	Location* vahta = loadLocation(7, "../sprites/vahta.ascii");
	Entity* dean = loadEntity(5, 7, 1, "../sprites/dean.ascii", 3, 9);
	dean->interact = flagableDialogInteract, dean->dial = loadDialogFromConsts(
			"DeKaH CKa3aJl He BblHocuTb cop u3 u36blMr /7. pyraJlc9 c Jlapucou", (const int[]){39, 26}, 2, 1, 5, 1);
	Entity* skud = loadEntity(3, 6, 3, "../sprites/skud.ascii", 7, 60);
	skud->interact = giveFlagInteract, skud->dial = loadDialogFromConsts(
			"FeJluKc u3 ZVO-12-26 BblxoDuJl /7o3DHo", (const int[]){38}, 1, 4, 60, 3);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"PaHo yxoDuTb", (const int[]){12}, 1, -5, 3, 7);
	addEntity(vahta, door);
	addEntity(vahta, dean);
	addEntity(vahta, skud);

	Location* department = loadLocation(7, "../sprites/department.ascii");
	Entity* larisa = loadEntity(5, 5, 1, "../sprites/larisa.ascii", 7, 60);
	larisa->interact = giveFlagInteract, larisa->dial = loadDialogFromConsts(
			"OH yJlu4uJl B /7JlaruaTe FeJluKca", (const int[]){33}, 1, 3, 55, 1);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagInteract, door->dial = loadDialogFromConsts(
			"PaHo yxoDuTb", (const int[]){12}, 1, -5, 3, 7);
	board = loadEntity(5, 33, 2, "../sprites/board.ascii", -4, 12);
	board->interact = toggleInteract, board->dial =
		loadDialogFromConsts("KaFeDpa LLluLLlMaTa uuu", (const int[]){23}, 1, -4, 12, 7);
	Entity* kalik = loadEntity(4, 6, 3, "../sprites/kalik.ascii", 8, 54);
	kalik->interact = toggleInteract, kalik->dial =
		loadDialogFromConsts("(KaJlb9H) 4ux-/7blx", (const int[]){19}, 1, 8, 54, 7);
	Entity* myxomop = loadEntity(3, 5, 1, "../sprites/myxomop.ascii", 15, 40);
	myxomop->interact = toggleInteract, myxomop->dial =
		loadDialogFromConsts("yrJly6JleHHoe u3y4eHue MATAHa", (const int[]){29}, 1, 15, 40, 7);
	addEntity(department, door);
	addEntity(department, board);
	addEntity(department, larisa);
	addEntity(department, kalik);
	addEntity(department, myxomop);

	Location* obsch = loadLocation(7, "../sprites/obsch.ascii");
	Entity* neighbour = loadEntity(5, 5, 4, "../sprites/neighbour.ascii", 7, 60);
	neighbour->interact = giveFlagInteract, neighbour->dial = loadDialogFromConsts(
			"Da, Mo>l<eLLlb Bce cMoTpeTb", (const int[]){27}, 1, 3, 60, 1);
	Entity* tr = loadEntity(2, 4, 1, "../sprites/tr.ascii", 20, 15);
	tr->interact = flagableDialogInteract, tr->dial = loadDialogFromConsts(
			"A ecJlu coceD /7poTuB?KpoBb", (const int[]){22, 5}, 2, 16, 15, 1);
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlag2Interact, door->dial = loadDialogFromConsts(
			"PaHo yxoDuTb", (const int[]){12}, 1, -5, 3, 7);
	Entity* bed = loadEntity(5, 18, 2, "../sprites/bed.ascii", -4, 12);
	bed->interact = toggleInteract, bed->dial = loadDialogFromConsts(
			"o6LLl,ara /7Ty MEMPA", (const int[]){20}, 1, -4, 12, 7);
	addEntity(obsch, door);
	addEntity(obsch, bed);
	addEntity(obsch, neighbour);
	addEntity(obsch, tr);

	Location* final = loadLocation(7, "../sprites/cabinet.ascii");
	board = loadEntity(5, 33, 2, "../sprites/board.ascii", -4, 12);
	board->interact = toggleInteract, board->dial =
		loadDialogFromConsts("Y>l<e oTMblJlu", (const int[]){14}, 1, -4, 12, 7);
	Entity* felix = loadEntity(5, 5, 2, "../sprites/felix.ascii", 3, 50);
	felix->interact = longFlagInteract, felix->dial = loadDialogFromConsts(
			"9 ero He TporaJl!B cMblCJle mo9 TeTpaDb?KaKoro 4ePTa!YMoJl9l-0, 3a6yDb!", (const int[]){17, 23, 13, 18}, 4, 0, 50, 2);
	table = loadEntity(3, 13, 3, "../sprites/table.ascii", 2, 65);
	table->dial = loadDialogFromConsts("/7blTaJluCb oTMblTb", (const int[]){19}, 1, 3, 67, 7),
	table->interact = dialogInteract;
	door = loadEntity(6, 5, 3, "../sprites/door.ascii", -5, 3);
	door->interact = checkFlagFinal, door->dial = loadDialogFromConsts(
			"PaHo yxoDuTb", (const int[]){12}, 1, -5, 3, 7);
	addEntity(final, door);
	addEntity(final, board);
	addEntity(final, table);
	addEntity(final, felix);

	game->startRoom->next = cabinet;
	cabinet->next = vahta;
	vahta->next = department;
	department->next = obsch;
	obsch->next = final;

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
