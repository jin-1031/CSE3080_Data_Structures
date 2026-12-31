#include <time.h>
#define main hanoi_example
#include "../Project1/hanoi.c"
#undef main

int main(void) {
    const unsigned sizes[] = {3, 10, 15, 20};
    const int runs = 1000000;
    uint64_t (*volatile call)(unsigned) = hanoi;
    for (int i = 0; i < 4; ++i) {
        volatile uint64_t moves = 0;
        clock_t begin = clock();
        for (int j = 0; j < runs; ++j) moves = call(sizes[i]);
        clock_t end = clock();
        printf("%u %" PRIu64 " %.3f ms\n", sizes[i], moves,
               1000.0 * (end - begin) / CLOCKS_PER_SEC);
    }
}
