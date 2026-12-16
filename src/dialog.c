#include <stdlib.h>
#include <ncurses.h>
#include "dialog.h"
#include "location.h"
#include "utils.h"

Dialog* loadDialog(char** str, int* len, int count, int y, int x, int color) {
	Dialog* dial = malloc(sizeof(Dialog));
	EXPECT_PTR(!dial, "Failed to allocate memory for dialog");
	dial->count = 0, dial->y = y + OFFSET_Y, dial->x = x + OFFSET_X, dial->color = color,
		dial->visible = false, dial->current = 0, dial->count = count,
		dial->len = len, dial->str = str;

	return dial;
}

Dialog* loadDialogFromConsts(const char* str, const int* len, int count, int y, int x, int color) {
	char** s = malloc(sizeof(char*) * count);
	EXPECT_PTR(!s, "[DLFC1] Failed to allocate memory");
	int* a = malloc(sizeof(int) * count);
	EXPECT_PTR(!a, "[DLFC2] Failed to allocate memory");

	int last = 0;
	for (int i = 0; i < count; i++) {
		EXPECT_PTR(!(s[i] = malloc(len[i] * sizeof(char))),
				"[DLFC3] Failed to allocate memory");
		a[i] = len[i];
		for (int j = 0; j < len[i]; j++)
			s[i][j] = str[j + last];

		last += len[i];
	}

	return loadDialog(s, a, count, y, x, color);
}

Dialog* setEmptyDialog() {
	Dialog* dial = malloc(sizeof(Dialog));
	dial->visible = false;
	return dial;
}

int	drawDialog(Dialog* dial) {
	attron(COLOR_PAIR(dial->color));
	for (int i = dial->x; i < dial->x + dial->len[dial->current] + 4; i++) {
		mvprintw(dial->y, i, "#");
		mvprintw(dial->y + 2, i, "#");
	}
	mvprintw(dial->y + 1, dial->x, "# ");
	mvprintw(dial->y + 1, dial->x + dial->len[dial->current] + 2, " #");
	mvprintw(dial->y + 1, dial->x + 2, "%s", dial->str[dial->current]);
	attroff(COLOR_PAIR(dial->color));
	return 0;
}

void incrementDialog(Dialog* dial) {
	dial->current++;
	if (dial->current >= dial->count)
		dial->current = 0;
}

void destroyDialog(Dialog* dial) {
	free(dial->str);
	free(dial);
}
