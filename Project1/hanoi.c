#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t hanoi(unsigned n) {
    if (n == 1) return 1;
    return 2 * hanoi(n - 1) + 1;
}

int main(void) {
    char line[128], *end;
    if (!fgets(line, sizeof line, stdin)) return 1;
    errno = 0;
    long n = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t' || *end == '\r') ++end;
    if (errno || n < 1 || n > 64 || (*end != '\n' && (*end || !feof(stdin)))) {
        fprintf(stderr, "원판 수는 1부터 64까지의 정수여야 합니다.\n");
        return 1;
    }
    printf("%" PRIu64 "\n", hanoi((unsigned)n));
    return 0;
}
