#include <ncurses.h>
#include "screenman.h"

int startScreen() {
	initscr();

	cbreak();
	noecho();
	nodelay(stdscr, TRUE);
	curs_set(0);

	if (!has_colors()) return -1;

	init_pair(0, COLOR_BLACK, COLOR_BLACK);
	init_pair(1, COLOR_RED, COLOR_BLACK);
	init_pair(2, COLOR_GREEN, COLOR_BLACK);
	init_pair(3, COLOR_BLUE, COLOR_BLACK);
	init_pair(4, COLOR_CYAN, COLOR_BLACK);
	init_pair(5, COLOR_YELLOW, COLOR_BLACK);
	init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
	init_pair(7, COLOR_WHITE, COLOR_BLACK);

	start_color();

	return 0;
}
