// Assignment 1, Problem 3: Matrix multiplication: row-order vs column-order access

#include <iostream>
#include <ctime>
using namespace std;

const int MAX = 600;
double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX], D[MAX][MAX];

int main() {
    int n;
    cin >> n;
    if (n < 1 || n > MAX) {
        cout << "Size must be 1 to " << MAX << endl;
        return 0;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = 1.0;
            B[i][j] = 2.0;
            C[i][j] = 0;
            D[i][j] = 0;
        }
    }

    // i-k-j order: walks memory row by row (cache friendly)
    clock_t t0 = clock();
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // j-k-i order: jumps down columns (cache unfriendly)
    clock_t t1 = clock();
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                D[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    clock_t t2 = clock();

    // Check both results match
    bool same = true;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (C[i][j] != D[i][j]) {
                same = false;
            }
        }
    }
    cout << "C[0][0]=" << C[0][0] << "  same result: ";
    if (same) {
        cout << "yes" << endl;
    } else {
        cout << "no" << endl;
    }
    cout << "Row-order (ikj) ms: " << (t1 - t0) * 1000.0 / CLOCKS_PER_SEC << endl;
    cout << "Column-order (jki) ms: " << (t2 - t1) * 1000.0 / CLOCKS_PER_SEC << endl;
    return 0;
}
