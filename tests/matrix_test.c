#include <assert.h>
#define main matrix_example
#include "../Project3/madd.c"
#undef main

// 각 원소가 행과 열 양쪽에 같은 주소로 연결되었는지 검사한다.
static void check(matrix_pointer root, int m, int n, int *values) {
    matrix_pointer seen[MAX_SIZE][MAX_SIZE] = {0};
    assert(root && root->u.entry.row == m && root->u.entry.col == n);
    int count = 0;
    matrix_pointer h = root->right;
    for (int r = 0; r < m; ++r, h = h->u.next) {
        matrix_pointer p = h->right;
        for (int c = 0; c < n; ++c) {
            if (!values[r*n+c]) continue;
            assert(p != h && p->tag == entry);
            assert(p->u.entry.row == r && p->u.entry.col == c);
            assert(p->u.entry.value == values[r*n+c]);
            seen[r][c] = p;
            p = p->right;
            ++count;
        }
        assert(p == h);
    }
    assert(count == root->u.entry.value);
    h = root->right;
    for (int c = 0; c < n; ++c, h = h->u.next) {
        matrix_pointer p = h->down;
        for (int r = 0; r < m; ++r) {
            if (!seen[r][c]) continue;
            assert(p == seen[r][c]);
            p = p->down;
        }
        assert(p == h);
    }
}

static matrix_pointer make(int m, int n, int *values) {
    FILE *f = tmpfile();
    assert(f);
    fprintf(f, "%d %d\n", m, n);
    for (int i = 0; i < m*n; ++i) fprintf(f, "%d ", values[i]);
    rewind(f);
    matrix_pointer p = mread(f);
    fclose(f);
    return p;
}

int main(void) {
    srand(3080);
    int x[2500], y[2500], z[2500];
    const int sizes[] = {1, 2, 6, 7, 50};
    for (int k = 0; k < 250; ++k) {
        int m = sizes[k%5], n = sizes[k/5%5];
        for (int i = 0; i < m*n; ++i) {
            x[i] = k < 25 || rand()%4 ? 0 : rand()%101-50;
            y[i] = k < 50 ? -x[i] : (rand()%4 ? 0 : rand()%101-50);
            z[i] = x[i] + y[i];
        }
        matrix_pointer a = make(m,n,x), b = make(m,n,y), d = madd(a,b);
        check(a,m,n,x);
        check(b,m,n,y);
        merase(&a);
        merase(&b);
        check(d,m,n,z);
        merase(&d);
        merase(&d);
        assert(!a && !b && !d);
    }
}
