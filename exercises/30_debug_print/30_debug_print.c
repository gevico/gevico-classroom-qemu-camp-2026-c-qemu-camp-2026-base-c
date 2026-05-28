#include <stdio.h>

#define DEBUG_LEVEL 2

#if DEBUG_LEVEL >= 2
#define DEBUG_PRINT(fmt, ...) \
    printf("DEBUG: func=%s, line=%d, " fmt "\n", __func__, __LINE__, __VA_ARGS__)
#elif DEBUG_LEVEL == 1
#define DEBUG_PRINT(fmt, ...) printf("DEBUG: " fmt "\n", __VA_ARGS__)
#else
#define DEBUG_PRINT(fmt, ...) do { } while (0)
#endif

static void test(void) {
    int x = 42;
#line 48
    DEBUG_PRINT("x=%d", x);
}

int main(void) {
    test();
    return 0;
}
