// Problem 1.4 / 1.5: Sparse matrix: compact form, simple transpose, fast transpose
// Difficulty: Medium

#include <iostream>
using namespace std;

// One non-zero term: row, column, value
struct T {
    int r, c, v;
};

void show(T a[]) {
    cout << "row col val\n";
    for (int i = 0; i <= a[0].v; i++) {
        cout << a[i].r << "   " << a[i].c << "   " << a[i].v << endl;
    }
}

// Simple transpose: one full scan per column
void simple(T a[], T b[]) {
    b[0] = {a[0].c, a[0].r, a[0].v};
    int k = 1;
    for (int col = 0; col < a[0].c; col++) {
        for (int i = 1; i <= a[0].v; i++) {
            if (a[i].c == col) {
                b[k++] = {a[i].c, a[i].r, a[i].v};
            }
        }
    }
}

// Fast transpose: count per column, then place each term directly
void fastT(T a[], T b[]) {
    int cnt[100] = {0}, pos[100];
    b[0] = {a[0].c, a[0].r, a[0].v};
    for (int i = 1; i <= a[0].v; i++) {
        cnt[a[i].c]++;
    }
    pos[0] = 1;
    for (int c = 1; c < a[0].c; c++) {
        pos[c] = pos[c - 1] + cnt[c - 1];
    }
    for (int i = 1; i <= a[0].v; i++) {
        int p = pos[a[i].c]++;
        b[p] = {a[i].c, a[i].r, a[i].v};
    }
}

int main() {
    int r, c, x, k = 0;
    T a[1001], b[1001];
    cin >> r >> c;
    if (r > 100 || c > 100) {
        cout << "Max 100x100\n";
        return 0;
    }
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> x;
            if (x && k < 1000) {
                a[++k] = {i, j, x};
            }
        }
    }
    a[0] = {r, c, k};
    if (k * 2 < r * c) {
        cout << "Sparse";
    } else {
        cout << "Not sparse";
    }
    cout << "\nOriginal:\n";
    show(a);
    simple(a, b);
    cout << "Simple transpose:\n";
    show(b);
    fastT(a, b);
    cout << "Fast transpose:\n";
    show(b);
}
