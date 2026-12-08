// Assignment 1, Problem 5: Sparse matrix - fast transpose (triplet form)

#include <iostream>
using namespace std;

// One non-zero term: row, column, value
// Row 0 of the table stores: total rows, total columns, number of non-zeros
struct Term {
    int row, col, val;
};

void display(Term a[]) {
    cout << "row col val\n";
    for (int i = 0; i <= a[0].val; i++) {
        cout << a[i].row << "   " << a[i].col << "   " << a[i].val << endl;
    }
}

// Fast transpose:
// 1. count how many terms are in each column
// 2. find the starting position of each column in the answer
// 3. put every term directly in its place
void fastTranspose(Term a[], Term b[]) {
    int count[10] = {0}, start[10];
    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].val = a[0].val;

    for (int i = 1; i <= a[0].val; i++) {
        count[a[i].col]++;
    }
    start[0] = 1;
    for (int c = 1; c < a[0].col; c++) {
        start[c] = start[c - 1] + count[c - 1];
    }
    for (int i = 1; i <= a[0].val; i++) {
        int p = start[a[i].col];
        b[p].row = a[i].col;
        b[p].col = a[i].row;
        b[p].val = a[i].val;
        start[a[i].col]++;
    }
}

int main() {
    int r, c, x, k = 0;
    Term a[101], b[101];
    cin >> r >> c;
    if (r > 10 || c > 10) {
        cout << "Max 10x10\n";
        return 0;
    }

    // Read the matrix and keep only non-zero values
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> x;
            if (x != 0) {
                k++;
                a[k].row = i;
                a[k].col = j;
                a[k].val = x;
            }
        }
    }
    a[0].row = r;
    a[0].col = c;
    a[0].val = k;

    cout << "Original:\n";
    display(a);
    fastTranspose(a, b);
    cout << "Fast transpose:\n";
    display(b);
    return 0;
}
