#include <ncurses.h>
#include <threads.h>
#include "utils.h"
#include "screenman.h"
#include "player.h"
#include "game.h"

int thrd(void* arg);

int main(void) {
	Game*		game = loadGameResources();
	ScreenMan	man = {loadPlayer(LOCATION_H / 4 * 3, LOCATION_W / 2 - 3, 5, 5, 5, "../sprites/player.ascii"), game->startRoom};
	long		start = startScreen(&man);

	thrd_t thrd_id;
	if (thrd_create(&thrd_id, thrd, NULL) != thrd_success) {
		endwin();
		printf("ERR: epic fail with thread\n");
		goto cleanup;
	}

    while (man.loc != NULL) {
		if (drawScreenFrame(&man, start)) goto cleanup;
    }

cleanup:
	endwin();
	destroyScreenMan(man);
    return 0;
}

int thrd(void* arg) {
	playSound("../music/kr.mp3");
	return 0;
}
