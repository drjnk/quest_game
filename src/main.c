#include <ncurses.h>
#include <locale.h>
#include "screenman.h"
#include "player.h"
#include "game.h"

int main(void) {
	setlocale(LC_ALL, "");

	Game*		game = loadGameResources();
	ScreenMan	man = {loadPlayer(LOCATION_H / 4 * 3, LOCATION_W / 2 - 3, 5, 5, 5, "../sprites/player.ascii"), game->startRoom};
	long		start = startScreen(&man);

    while (man.loc != NULL) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}
