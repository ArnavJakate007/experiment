// Problem 1.2: Magic square of order n (odd and even)
// Difficulty: Hard

#include <iostream>
#include <iomanip>
using namespace std;
int m[50][50];

// Siamese method; fills an n x n block starting at (r0, c0)
void odd(int n, int r0, int c0, int add) {
    int i = 0, j = n / 2;
    for (int k = 1; k <= n * n; k++) {
        m[r0 + i][c0 + j] = k + add;
        int ni = (i - 1 + n) % n, nj = (j + 1) % n;
        if (m[r0 + ni][c0 + nj]) {
            i = (i + 1) % n;
        } else {
            i = ni;
            j = nj;
        }
    }
}

// n divisible by 4: complement the diagonal cells of each 4x4 block
void doublyEven(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int v = i * n + j + 1;
            bool diag = (i % 4 == j % 4) || (i % 4 + j % 4 == 3);
            if (diag) {
                m[i][j] = n * n + 1 - v;
            } else {
                m[i][j] = v;
            }
        }
    }
}

// n = 6, 10, ...: four odd squares, then swap selected columns
void singlyEven(int n) {
    int h = n / 2, s = h * h, k = (n - 2) / 4;
    odd(h, 0, 0, 0);
    odd(h, h, h, s);
    odd(h, 0, h, 2 * s);
    odd(h, h, 0, 3 * s);
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < n; j++) {
            bool sw;
            if (j < h) {
                if (i == h / 2) {
                    sw = (j >= 1 && j <= k);
                } else {
                    sw = (j < k);
                }
            } else {
                sw = (j > n - k);
            }
            if (sw) {
                int t = m[i][j];
                m[i][j] = m[i + h][j];
                m[i + h][j] = t;
            }
        }
    }
}

// Check every row, column and both diagonals
bool verify(int n) {
    int target = n * (n * n + 1) / 2, d1 = 0, d2 = 0;
    for (int i = 0; i < n; i++) {
        int r = 0, c = 0;
        for (int j = 0; j < n; j++) {
            r += m[i][j];
            c += m[j][i];
        }
        if (r != target || c != target) {
            return false;
        }
        d1 += m[i][i];
        d2 += m[i][n - 1 - i];
    }
    return d1 == target && d2 == target;
}

int main() {
    int n;
    cin >> n;
    if (n < 1 || n == 2 || n > 50) {
        cout << "No magic square / out of range\n";
        return 0;
    }
    if (n % 2) {
        odd(n, 0, 0, 0);
    } else if (n % 4 == 0) {
        doublyEven(n);
    } else {
        singlyEven(n);
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << setw(4) << m[i][j];
        }
        cout << endl;
    }
    if (verify(n)) {
        cout << "Verified, sum = ";
    } else {
        cout << "Failed, expected ";
    }
    cout << n * (n * n + 1) / 2 << endl;
}
