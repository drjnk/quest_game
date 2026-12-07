#include <ncurses.h>
#include <stdlib.h>
#include "screenman.h"
#include "sprite.h"

int main() {
	if (startScreen()) {
		mvprintw(0, 0, "The terminal doesn't support colors");
		goto cleanup;
	}

	Sprite* spr = loadSprite(3, 3, 1, "../sprites/player.ascii");
	int x = 3, y = 3;

	//while (true) {
		erase();
		drawSprite(x, y, spr);
		refresh();
		/*switch (getch()) {
			case 'q':
				goto cleanup;
				break;
			case 's':
				y++;
				break;
			case 'w':
				if (y > 0) y--;
				break;
		}*/
	//}
	
	while (true) {}

cleanup:
	//free(spr);
	//endwin();
	return 0;
}
