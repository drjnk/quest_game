#include <ncurses.h>
#include "../include/screenman.h"
#include "../include/sprite.h"

#define EXPECT_MAIN(code, err_msg) if (code) { \
	printf("ERR: %s\n", err_msg); \
	goto cleanup; \
}

int main() {
	ScreenMan scrman = {80, 25};
	EXPECT_MAIN(initScreenMan(&scrman), "Terminal has no colours support");
	Sprite* player = loadSprite("../sprites/player.ascii", 15, 30, 1);

	while (true) {
		// EXPECT_MAIN(drawFrame(&scrman, getch()), "Failed to draw frame");
		drawSprite(player, 0, 0);
	}

	cleanup:
		endwin();
		onTerminate(&scrman);
		return 0;
}
