#pragma once
#include <ncurses.h>

#define EXPECT(code, err_msg) if (code) { \
	attron(COLOR_PAIR(1)); \
	mvprintw(0, 0, "%s", err_msg); \
	attroff(COLOR_PAIR(1)); \
	return -1; \
}

#define EXPECT_PTR(code, err_msg) if (code) { \
	attron(COLOR_PAIR(1)); \
	mvprintw(0, 0, "%s", err_msg); \
	attroff(COLOR_PAIR(1)); \
	return NULL; \
}

#define OFFSET_Y 5
#define OFFSET_X 5

long getTimeInMs();
