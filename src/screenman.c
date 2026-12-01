#include <ncurses.h>
#include <stdlib.h>
#include "../include/screenman.h"
#include "../include/utils.h"

int		initScreenMan(ScreenMan* screenman) {
	initscr();

	EXPECT(!has_colors(), "This terminal doesn't support colors");
	start_color();

	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	nodelay(stdscr, TRUE);
	curs_set(0);

	return 0;
}

int		drawFrame(ScreenMan* screenman, int ch) {
	// TODO: implement draw frame
	return 0;
}

void	onTerminate(ScreenMan* screenman) {
	free(screenman->current);
}
