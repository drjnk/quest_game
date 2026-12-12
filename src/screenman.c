#include <ncurses.h>
#include "screenman.h"
#include "location.h"
#include "utils.h"

#define FRAME_MS 33

long startScreen() {
    initscr();
	if (!has_colors()) return 0L;

    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);
    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);


	cbreak();
	noecho();
	nodelay(stdscr, TRUE);
	keypad(stdscr, TRUE);
	curs_set(0);

	init_pair(0, COLOR_BLACK, COLOR_BLACK);
	init_pair(1, COLOR_RED, COLOR_BLACK);
	init_pair(2, COLOR_GREEN, COLOR_BLACK);
	init_pair(3, COLOR_BLUE, COLOR_BLACK);
	init_pair(4, COLOR_CYAN, COLOR_BLACK);
	init_pair(5, COLOR_YELLOW, COLOR_BLACK);
	init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
	init_pair(7, COLOR_WHITE, COLOR_BLACK);

	start_color();
    long start = getTimeInMs();

	return start;
}

int drawScreenFrame(ScreenMan* man, long start) {
	long frame_start = getTimeInMs();

	erase();

	int my, mx;
	getmaxyx(stdscr, my, mx);
	int result = drawLocation(my, mx, man->loc);
	result += drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx);
	for (int i = 0; i < man->loc->_entCounter; i++) {
		drawEntity(man->loc->entities[i]);
	}

	refresh();

	long elapsed = getTimeInMs() - frame_start;
	if (elapsed < FRAME_MS) napms((int)(FRAME_MS - elapsed));
	return result;
}

void destroyScreenMan(ScreenMan man) {
	destroyPlayer(man.pl);
	destroyLocation(man.loc);
}
