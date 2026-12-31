#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h> // malloc, free 함수를 사용하기 위해 필요

#define MAX_SIZE 50


typedef enum { head, entry } tagfield;

typedef struct matrix_node* matrix_pointer;

typedef struct entry_node {
    int row; // 행 번호
    int col; // 열 번호
    int value; // 행렬 요소의 값
} entry_node;

typedef struct matrix_node {
    matrix_pointer down; // 다음 행을 가리키는 포인터
    matrix_pointer right; // 다음 열을 가리키는 포인터
    tagfield tag; // 노드의 타입

    union { // tag에 따라 둘 중 하나가 선택
        matrix_pointer next; // 다음 헤더 노드를 가리키는 포인터
        entry_node entry; // 실제 행렬 요소
    } u;
} matrix_node;

// 행과 열의 끝을 기억해 정렬된 원소를 상수 시간에 연결한다.
typedef struct {
    matrix_pointer root;
    matrix_pointer headers[MAX_SIZE], rows[MAX_SIZE], cols[MAX_SIZE];
} builder;

void merase(matrix_pointer *matrix) {
    if (!matrix || !*matrix) return;
    matrix_pointer root = *matrix, h = root->right;
    while (h != root) {
        matrix_pointer curr = h->right;
        while (curr != h) {
            matrix_pointer next = curr->right;
            free(curr);
            curr = next;
        }
        matrix_pointer next = h->u.next;
        free(h);
        h = next;
    }
    free(root);
    *matrix = NULL;
}

static bool init(builder *b, int rows, int cols) {
    if (rows < 1 || rows > MAX_SIZE || cols < 1 || cols > MAX_SIZE) return false;
    matrix_pointer root = calloc(1, sizeof *root);
    if (!root) return false;
    b->root = root;
    root->tag = entry;
    root->u.entry = (entry_node){rows, cols, 0};
    root->right = root;
    matrix_pointer *link = &root->right;
    for (int i = 0; i < rows || i < cols; ++i) {
        matrix_pointer h = malloc(sizeof *h);
        if (!h) {
            merase(&b->root);
            return false;
        }
        h->tag = head;
        h->right = h->down = h;
        h->u.next = root;
        *link = h;
        link = &h->u.next;
        b->headers[i] = b->rows[i] = b->cols[i] = h;
    }
    return true;
}

static bool append(builder *b, int r, int c, int value) {
    if (!value) return true;
    matrix_pointer item = malloc(sizeof *item);
    if (!item) return false;
    item->tag = entry;
    item->u.entry = (entry_node){r, c, value};
    item->right = b->headers[r];
    item->down = b->headers[c];
    b->rows[r]->right = item;
    b->cols[c]->down = item;
    b->rows[r] = b->cols[c] = item;
    ++b->root->u.entry.value;
    return true;
}

static bool read_int(FILE *fp, int *value) {
    int c;
    do { c = fgetc(fp); } while (isspace(c));
    bool negative = c == '-';
    if (negative || c == '+') c = fgetc(fp);
    if (!isdigit(c)) return false;
    long long n = 0;
    do {
        n = n * 10 + (c - '0');
        if (n > (negative ? -(long long)INT_MIN : INT_MAX)) return false;
        c = fgetc(fp);
    } while (isdigit(c));
    if (c != EOF && !isspace(c)) return false;
    *value = (int)(negative ? -n : n);
    return true;
}

matrix_pointer mread(FILE *fp) {
    builder b;
    int rows, cols, value;
    if (!fp || !read_int(fp, &rows) || !read_int(fp, &cols) || !init(&b, rows, cols))
        return NULL;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (!read_int(fp, &value) || !append(&b, r, c, value)) {
                merase(&b.root);
                return NULL;
            }
        }
    }
    return b.root;
}

void mwrite(matrix_pointer root) {
    if (!root) {
        puts("비어 있는 행렬입니다.");
        return;
    }
    matrix_pointer h = root->right;
    for (int r = 0; r < root->u.entry.row; ++r, h = h->u.next) {
        matrix_pointer p = h->right;
        for (int c = 0; c < root->u.entry.col; ++c) {
            int value = 0;
            if (p != h && p->u.entry.col == c) {
                value = p->u.entry.value;
                p = p->right;
            }
            printf("%d%c", value, c + 1 == root->u.entry.col ? '\n' : ' ');
        }
    }
}

matrix_pointer madd(matrix_pointer a, matrix_pointer b) {
    if (!a || !b) return NULL;
    int rows = a->u.entry.row, cols = a->u.entry.col;
    if (rows != b->u.entry.row || cols != b->u.entry.col) return NULL;
    builder sum;
    if (!init(&sum, rows, cols)) return NULL;
    matrix_pointer ha = a->right, hb = b->right;
    for (int r = 0; r < rows; ++r, ha = ha->u.next, hb = hb->u.next) {
        matrix_pointer x = ha->right, y = hb->right;
        while (x != ha || y != hb) {
            int cx = x == ha ? cols : x->u.entry.col;
            int cy = y == hb ? cols : y->u.entry.col;
            int c = cx < cy ? cx : cy;
            long long value = 0;
            if (cx == c) {
                value += x->u.entry.value;
                x = x->right;
            }
            if (cy == c) {
                value += y->u.entry.value;
                y = y->right;
            }
            if (value < INT_MIN || value > INT_MAX || !append(&sum, r, c, (int)value)) {
                merase(&sum.root);
                return NULL;
            }
        }
    }
    return sum.root;
}

static matrix_pointer load(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return NULL;
    matrix_pointer matrix = mread(fp);
    fclose(fp);
    return matrix;
}

int main(void) {
    matrix_pointer a = load("A.txt"), b = load("B.txt");
    matrix_pointer d = madd(a, b);
    if (!d) {
        fprintf(stderr, "입력 파일, 행렬 크기 또는 원소의 합을 확인하세요.\n");
        merase(&a);
        merase(&b);
        return 1;
    }
    puts("A");
    mwrite(a);
    puts("B");
    mwrite(b);
    puts("A + B");
    mwrite(d);
    merase(&d);
    merase(&a);
    merase(&b);
    mwrite(a);
    mwrite(b);
    mwrite(d);
    return 0;
}
