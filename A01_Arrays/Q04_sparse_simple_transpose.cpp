// Assignment 1, Problem 4: Sparse matrix - compact form, display, simple transpose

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

// Simple transpose: for every column, scan all terms
void simpleTranspose(Term a[], Term b[]) {
    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].val = a[0].val;
    int k = 1;
    for (int c = 0; c < a[0].col; c++) {
        for (int i = 1; i <= a[0].val; i++) {
            if (a[i].col == c) {
                b[k].row = a[i].col;
                b[k].col = a[i].row;
                b[k].val = a[i].val;
                k++;
            }
        }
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

    if (k * 2 < r * c) {
        cout << "Sparse";
    } else {
        cout << "Not sparse";
    }
    cout << "\nOriginal:\n";
    display(a);
    simpleTranspose(a, b);
    cout << "Simple transpose:\n";
    display(b);
    return 0;
}
