#pragma once
#include <ncurses.h>
#include <stddef.h>

typedef struct {
	char*	str;
	size_t	len;
	int		y, x;
	int		color;
	bool	visible;
} Dialogue;

Dialogue*	loadDialogue(const char* str, int len, int y, int x, int color);
int			drawDialogue(Dialogue* dial);
void		destroyDialogue(Dialogue* dial);
