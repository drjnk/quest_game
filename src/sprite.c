#include <stdlib.h>
#include "sprite.h"
#include "utils.h"

Sprite* loadSprite(size_t width, size_t height, int color, const char* path) {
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
	attron(COLOR_PAIR(spr->color));
	for (size_t i = 0; i < spr->height; i++) {
		mvprintw(y + i, x, "%s", spr->text[i]);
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
