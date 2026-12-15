#include <ncurses.h>
#include <stdlib.h>
#include "screenman.h"
#include "location.h"
#include "entity.h"
#include "player.h"
#include "dialog.h"

#define FRAME_MS   33	// ~30 FPS (по настроению)

int interact_dialog(int y, int x);

int main(void) {
	long start = startScreen();

	Player* pl = loadPlayer(1, 1, 1, 3, 3, "../sprites/player.ascii");
	Location* loc = loadLocation(2, "../sprites/location.ascii");
	ScreenMan man = {pl, loc};
	Entity* ent = loadEntity(3, 3, 6, "../sprites/entity.ascii", 15, 15);
	ent->interact = interact_dialog;

	char** lines = malloc(sizeof(char*) * 3);
	lines[0] = malloc(sizeof(char) * 4);
	lines[1] = malloc(sizeof(char) * 5);
	lines[2] = malloc(sizeof(char) * 6);

	lines[0] = "test";
	lines[1] = "test2";
	lines[2] = "test3!";

	int* lens = malloc(sizeof(int) * 3);
	lens[0] = 4;
	lens[1] = 5;
	lens[2] = 6;

	ent->dial = loadDialog(lines, lens, 3, 11, 15, 7);

	addEntity(loc, ent);

    while (true) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}

int interact_dialog(int y, int x) {
	return DIALOG_NEXT;
}
