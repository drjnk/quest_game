#include <stdlib.h>
#include "sprite.h"
#include "utils.h"

Sprite* loadSprite(size_t height, size_t width, int color, const char* path) {
	Sprite* spr = malloc(sizeof(Sprite));
	spr->width = width;
	spr->height = height;
	spr->color = color;

	FILE* f = fopen(path, "r");
	EXPECT_PTR(!f, "Sprite file doesn't exist");
	EXPECT_PTR(!(spr->text = malloc(sizeof(char*) * height)), "Failed to allocate memory for sprite");
	for (size_t i = 0; i < height; i++) {
		EXPECT_PTR(!(spr->text[i] = malloc(sizeof(char) * (width + 1))), "Failed to allocate memory for sprite line");
		fgets(spr->text[i], width + 1, f);
		fgetc(f);
	}

	return spr;
}

void drawSprite(int y, int x, Sprite* spr) {
	y += OFFSET_Y;
	x += OFFSET_X;
	attron(COLOR_PAIR(spr->color));
	for (size_t i = 0; i < spr->height; i++) {
		for (size_t j = 0; j < spr->width; j++)
			if (spr->text[i][j] != ' ') mvprintw(y + i, x + j, "%c", spr->text[i][j]);
	}
	attroff(COLOR_PAIR(spr->color));
}

void destroySprite(Sprite* spr) {
	for (size_t i = 0; i < spr->height; i++) {
		free(spr->text[i]);
	}
	free(spr->text);
	free(spr);
}
