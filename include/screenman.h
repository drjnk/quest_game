// Screen Manager

#pragma once

#include <stddef.h>
#include "location.h"

typedef struct {
	size_t		width, height;
	Location*	current;
} ScreenMan;

int		initScreenMan(ScreenMan* screenman);
int		drawFrame(ScreenMan* screenman, int ch);
void	onTerminate(ScreenMan* screenman);
