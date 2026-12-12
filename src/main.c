#include <ncurses.h>
#include "screenman.h"
#include "location.h"
#include "entity.h"
#include "player.h"

#define FRAME_MS   33	// ~30 FPS (по настроению)

int main(void) {
	long start = startScreen();

	Player* pl = loadPlayer(1, 1, 1, 3, 3, "../sprites/player.ascii");
	Location* loc = loadLocation(2, "../sprites/location.ascii");
	ScreenMan man = {pl, loc};

	addEntity(loc, loadEntity(3, 3, 6, "../sprites/entity.ascii", 15, 15));

    while (true) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}
