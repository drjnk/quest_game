#include <ncurses.h>
#include <stdlib.h>
#include "../include/sprite.h"
#include "../include/utils.h"

Sprite*	loadSprite(const char* path, size_t width, size_t height, int colorPair) {
	FILE* f = fopen(path, "r");
	EXPECT_PTR(!f, "Failed to open sprite file");
	Sprite spr = {width++, height, NULL, colorPair};
	spr.text = malloc(sizeof(char*) * height);
	EXPECT_PTR(!spr.text, "Failed to allocate memory for sprite text");
	for (size_t i = 0; i < height; i++) {
		spr.text[i] = malloc(sizeof(char) * width);
		EXPECT_PTR(!spr.text[i], "Failed to allocate memory for sprite line");
		EXPECT_PTR(!fgets(spr.text[i], width, f), "Failed to read sprite line from file");
	}

	fclose(f);

	return &spr;
}

void		drawSprite(Sprite* spr, size_t pos_x, size_t pos_y) {
	for (size_t i = 0; i < spr->height; i++) {
		attron(COLOR_PAIR(spr->colorPair));
		mvprintw(pos_y + spr->height, pos_x, spr->text[i]);
		attroff(COLOR_PAIR(spr->colorPair));
	}
}

void	unloadSprite(Sprite* spr) {
	for (size_t i = 0; i < spr->height; i++)
		free(spr->text[i]);
	free(spr->text);
}
