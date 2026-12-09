#include <ncurses.h>
#include "screenman.h"
#include "player.h"

#define FRAME_MS   33	// ~30 FPS (по настроению)

int main(void) {
	long start = startScreen();

	ScreenMan man = {loadPlayer(0, 0, 1, 3, 3, "../sprites/player.ascii"), loadLocation(2, "../sprites/location.ascii")};
	int x = 0, y = 0;

    while (true) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}
