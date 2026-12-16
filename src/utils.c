#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "utils.h"

long getTimeInMs() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

double dist(int y1, int x1, int y2, int x2) {
	return sqrt((y2 - y1) * (y2 - y1) + (x2 - x1) * (x2 - x1));
}

void playSound(const char* path) {
	char* cmd = malloc(strlen(path) + 64 * sizeof(char));
	if (!cmd) {
		endwin();
		printf("ERR: failed to allocate memory for sound cmd");
		return;
	}
	snprintf(cmd, strlen(path) + 64, "ffplay -nodisp -volume 50 -loglevel quiet -autoexit %s", path);
	system(cmd);
	free(cmd);
}
