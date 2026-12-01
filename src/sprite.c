#include "../include/sprite.h"
#include <stdlib.h>
#include <stdio.h>

Sprite createSprite(const char* path, size_t size_x, size_t size_y) {
	FILE* f = fopen(path, "r");
	if (!f) { printf("err\n"); }
	// TODO: обработка ошибок
	Sprite spr;
	spr.text = malloc(sizeof(char*) * size_y);

	for (size_t i = 0; i < size_y; i++) {
		spr.text[i] = malloc(sizeof(char) * (size_x + 1));
		fgets(spr.text[i], size_x + 1, f);
	}

	spr.size_x = size_x, spr.size_y = size_y, spr.pos_x = 0, spr.pos_y = 0;

	return spr;
}

void unloadSprite(Sprite* spr) {
	for (size_t i = 0; i < spr->size_y; i++) {
		free(spr->text[i]);
	}
	free(spr->text);
}
