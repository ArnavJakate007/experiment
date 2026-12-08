// Problem 1.3: Matrix multiplication: row-order vs column-order access
// Difficulty: Medium

#include <iostream>
#include <vector>
#include <chrono>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<double> A(n * n, 1.0), B(n * n, 2.0), C(n * n, 0), D(n * n, 0);

    // i-k-j order: walks memory row by row (cache friendly)
    auto t0 = chrono::steady_clock::now();
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }

    // j-k-i order: jumps down columns (cache unfriendly)
    auto t1 = chrono::steady_clock::now();
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                D[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
    auto t2 = chrono::steady_clock::now();
    cout << "C[0][0]=" << C[0] << "  same result: ";
    if (C == D) {
        cout << "yes" << endl;
    } else {
        cout << "no" << endl;
    }
    cout << "Row-order (ikj) ms: "
         << chrono::duration<double, milli>(t1 - t0).count() << endl;
    cout << "Column-order (jki) ms: "
         << chrono::duration<double, milli>(t2 - t1).count() << endl;
}
