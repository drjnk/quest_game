#include <ncurses.h>
#include "screenman.h"
#include "player.h"

#define FRAME_MS   33	// ~30 FPS (по настроению)

int main(void) {
	long start = startScreen();

	ScreenMan man = {loadPlayer(1, 1, 1, 3, 3, "../sprites/player.ascii"), loadLocation(2, "../sprites/location.ascii")};

    while (true) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}
