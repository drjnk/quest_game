#include <ncurses.h>
#include <unistd.h>
#include "../include/sprite.h"

int main() {
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	nodelay(stdscr, TRUE);
	curs_set(0);

	bool running = true;

	Sprite player = createSprite("../sprites/player.ascii", 1, 1);

	while (running) {
		int ch = getch();
		if (ch == ERR) continue;

		clear();
		move(player.pos_y, player.pos_x);
		for (size_t i = 0; i < player.size_y; i++) {
			printw("%s\n", player.text[i]);
		}
		refresh();

		switch (ch) {
			case 'q':
				running = false;
				break;
			case 'w':
				player.pos_y++;
				break;
			case 's':
				player.pos_y--;
				if (player.pos_y < 0) player.pos_y = 0;
				break;
			case 'd':
				player.pos_x++;
				break;
			case 'a':
				player.pos_x--;
				if (player.pos_x < 0) player.pos_x = 0;
				break;
		}
	}
	endwin();
	unloadSprite(&player);
	return 0;
}
