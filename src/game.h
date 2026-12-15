#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <ncurses.h>
#include "utils.h"
#include "screenman.h"
#include "location.h"
#include "sprite.h"
#include "dialog.h"

typedef struct {
	Player*		pl;
	Location*	loc;
} Game;
