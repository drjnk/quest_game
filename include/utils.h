#pragma once

#define EXPECT(code, err_msg) if (code) { \
	printf("ERR: %s\n", err_msg); \
	return -1; \
}
#define EXPECT_PTR(code, err_msg) if (code) { \
	printf("ERR: %s\n", err_msg); \
	return NULL; \
}
