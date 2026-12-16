#pragma once
#include <ncurses.h>
#include <stddef.h>

typedef struct {
	char**	str;
	int*	len;
	int		y, x;
	int		color;
	int		count;
	bool	visible;
	int		current;
} Dialog;

Dialog*		loadDialog(char** str, int* len, int count, int y, int x, int color);
Dialog*		loadDialogFromConsts(const char* str, const int* len, int count, int y, int x, int color);
Dialog*		setEmptyDialog();
int			drawDialog(Dialog* dial);
void		incrementDialog(Dialog* dial);
void		destroyDialog(Dialog* dial);
