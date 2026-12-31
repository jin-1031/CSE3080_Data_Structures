#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARDS 20

typedef struct node {
    int index;
    struct node *link;
} node;

typedef struct {
    node *first;
} stack;

static bool push(stack *s, int index) {
    node *item = malloc(sizeof *item);
    if (!item) return false;
    *item = (node){index, s->first};
    s->first = item;
    return true;
}

static bool pop(stack *s) {
    node *item = s->first;
    if (!item) return false;
    s->first = item->link;
    free(item);
    return true;
}

int main(void) {
    stack heart = {0}, spade = {0};
    bool matched = true;
    int count = 0, c, status = 0;
    while ((c = getchar()) != EOF && c != '\n' && c != '\r') {
        if (count == MAX_CARDS || (c != '(' && c != ')' && c != '[' && c != ']')) {
            fprintf(stderr, "카드 종류 또는 개수가 올바르지 않습니다.\n");
            status = 1;
            break;
        }
        stack *s = (c == '(' || c == ')') ? &heart : &spade;
        if (c == '(' || c == '[') {
            if (!push(s, count)) {
                status = 1;
                break;
            }
        } else if (!pop(s)) {
            matched = false;
        }
        ++count;
    }
    if (ferror(stdin)) status = 1;
    if (!status) printf("%d\n", matched && !heart.first && !spade.first);
    while (pop(&heart)) {}
    while (pop(&spade)) {}
    return status;
}
