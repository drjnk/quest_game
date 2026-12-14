#include <ncurses.h>
#include "screenman.h"
#include "location.h"
#include "entity.h"
#include "player.h"
#include "dialogue.h"

#define FRAME_MS   33	// ~30 FPS (по настроению)

int interact_dialog(int y, int x);

int main(void) {
	long start = startScreen();

	Player* pl = loadPlayer(1, 1, 1, 3, 3, "../sprites/player.ascii");
	Location* loc = loadLocation(2, "../sprites/location.ascii");
	ScreenMan man = {pl, loc};
	Entity* ent = loadEntity(3, 3, 6, "../sprites/entity.ascii", 15, 15);
	ent->interact = interact_dialog;
	ent->dial = loadDialogue("test dialogue", 13, 11, 15, 7);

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
	return DIALOGUE_TOGGLE;
}
