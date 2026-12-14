#include <stdlib.h>
#include <ncurses.h>
#include "dialogue.h"
#include "utils.h"

Dialogue* loadDialogue(const char* str, int len, int y, int x, int color) {
	Dialogue* dial = malloc(sizeof(Dialogue));
	EXPECT_PTR(!(dial->str = malloc(sizeof(char) * len)),
			"Failed to allocate memory for dialogue str");
	for (int i = 0; i < len; i++) dial->str[i] = str[i];
	dial->y = y + OFFSET_Y, dial->x = x + OFFSET_X, dial->len = len, 
		dial->color = color, dial->visible = false;
	return dial;
}

int	drawDialogue(Dialogue* dial) {
	attron(COLOR_PAIR(dial->color));
	for (int i = dial->x; i < dial->x + dial->len + 4; i++) {
		mvprintw(dial->y, i, "#");
		mvprintw(dial->y + 2, i, "#");
	}
	mvprintw(dial->y + 1, dial->x, "# ");
	mvprintw(dial->y + 1, dial->x + dial->len + 2, " #");
	mvprintw(dial->y + 1, dial->x + 2, "%s", dial->str);
	attroff(COLOR_PAIR(dial->color));
	return 0;
}

void destroyDialogue(Dialogue* dial) {
	free(dial->str);
	free(dial);
}
