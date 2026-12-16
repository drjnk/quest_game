#include <ncurses.h>
#include "screenman.h"
#include "location.h"
#include "player.h"
#include "utils.h"

long startScreen(ScreenMan* man) {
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

	man->dial = man->loc->entities[0]->dial;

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
				man->dial->visible = false;
			drawn = true;
		}

	if (ch == 'e') {
		Entity* ent = nearestEntity(man->loc, man->pl);
		switch (ent->interact(
					ent->y + ent->spr->height - 1, ent->x + ent->spr->width / 2,
					man->pl->y + man->pl->spr->height - 1,
					man->pl->x + man->pl->spr->width / 2, man->loc->flag)) {
			case NEXT_LOCATION:
				man->loc->flag = 0;
				Location* temp = man->loc;
				man->loc = temp->next;
				destroyLocation(temp);
				return 0;
			case DIALOG_TOGGLE:
toggle:
				ent->dial->visible = !ent->dial->visible;
				man->dial = ent->dial;
				break;
			case DIALOG_NEXT:
				if (!ent->dial->visible)
					goto toggle;

				incrementDialog(ent->dial);
				break;
			case GIVE_FLAG:
				man->loc->flag = 1;
				goto toggle;
			case INCREMENT_FLAG:
increment:
				if (man->loc->flag == 1) man->loc->flag++;
				goto toggle;
			case CHANGE_DIALOG:
				incrementDialog(ent->dial);
				goto increment;
			case NOTHING:
				break;
			case END_GAME:
				return -1;
			case LONG_FLAG:
				if (man->dial->current == 0 && !(man->dial->visible)) goto toggle;
				if (man->dial->current == 3) man->loc->flag = 1;
				incrementDialog(ent->dial);
				break;
			default:
				printf("ERR: UB in entity.interact\n");
				return -1;
		}
	}

	for (Entity** ent = man->loc->entities; ent < man->loc->entities
			+ man->loc->entCounter; ent++) {
		if ((*ent)->y + (*ent)->spr->height - 1 >
				man->pl->y + man->pl->spr->height - 1 && !drawn) {
			if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
				man->dial->visible = false;
			drawn = true;
		}
		result += drawEntity(*ent);
	}

	if (!drawn || man->loc->entCounter == 0)
		if (drawFrameOfPlayer(man->pl, man->loc->tiles, my, mx, ch))
			if (man->loc->entCounter > 0)
				man->dial->visible = false;

	if (man->loc->entCounter > 0)
		if (man->dial->visible)
			drawDialog(man->dial);

	refresh();

	long elapsed = getTimeInMs() - frame_start;
	if (elapsed < FRAME_MS) napms((int)(FRAME_MS - elapsed));
	return result;
}

void destroyScreenMan(ScreenMan man) {
	destroyPlayer(man.pl);
	destroyLocation(man.loc);
}
