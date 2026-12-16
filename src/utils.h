#pragma once
#include <ncurses.h>

#define EXPECT(code, err_msg) if (code) { \
	endwin(); \
	printf("ERR: %s\n", err_msg); \
	return -1; \
}

#define EXPECT_PTR(code, err_msg) if (code) { \
	endwin(); \
	printf("ERR: %s\n", err_msg); \
	return NULL; \
}

#define OFFSET_Y 5
#define OFFSET_X 5

long	getTimeInMs();
double	dist(int y1, int x1, int y2, int x2);
void	playSound(const char* path);
