#include <ncurses.h>
#include "screenman.h"
#include "location.h"
#include "player.h"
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
	bool drawn = false;

	int ch = getch();

	if (man->loc->entCounter > 0)
		if (man->loc->entities[0]->y + man->loc->entities[0]->spr->height - 1
				> man->pl->y + man->pl->spr->height - 1) {
			if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
				man->loc->entities[man->dial]->dial->visible = false;
			drawn = true;
		}

	for (int i = 0; i < man->loc->entCounter; i++) {
		if (ch == 'e') {
			switch (man->loc->entities[i]->interact(
						man->loc->entities[i]->y + man->loc->entities[i]->spr->height - 1,
						man->loc->entities[i]->x + man->loc->entities[i]->spr->width / 2,
						man->pl->y + man->pl->spr->height - 1,
						man->pl->x + man->pl->spr->width / 2)) {
				case NEXT_LOCATION:
					Location* temp = man->loc;
					man->loc = man->loc->next;
					destroyLocation(temp);
					break;
				case DIALOG_TOGGLE:
toggle:
					man->loc->entities[i]->dial->visible = !man->loc
						->entities[i]->dial->visible;
					man->dial = i;
					break;
				case DIALOG_NEXT:
					if (!man->loc->entities[i]->dial->visible)
						goto toggle;

					incrementDialog(man->loc->entities[i]->dial);
					break;
				case NOTHING:
					break;
				default:
					printf("ERR: UB in entity[%d].interact\n", i);
					return -1;
			}
		}

		result += drawEntity(man->loc->entities[i]);
		if (man->loc->entities[i]->y + man->loc->entities[0]->spr->height - 1 >
				man->pl->y + man->pl->spr->height - 1 && !drawn) {
			if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
				man->loc->entities[man->dial]->dial->visible = false;
			drawn = true;
		}

	}

	if (man->loc->entCounter > 0)
		if (man->loc->entities[man->dial]->dial->visible)
			drawDialog(man->loc->entities[man->dial]->dial);

	if (!drawn) 
		if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
			man->loc->entities[man->dial]->dial->visible = false;
	if (man->loc->entCounter == 0)
		if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
			man->loc->entities[man->dial]->dial->visible = false;

	refresh();

	long elapsed = getTimeInMs() - frame_start;
	if (elapsed < FRAME_MS) napms((int)(FRAME_MS - elapsed));
	return result;
}

void destroyScreenMan(ScreenMan man) {
	destroyPlayer(man.pl);
	destroyLocation(man.loc);
}
