// Problem 11.1: Hash table with linear probing
// Difficulty: Easy

#include <iostream>
using namespace std;
const int M = 10;

int main() {
    int t[M], n, k;
    for (int i = 0; i < M; i++) {
        t[i] = -1;
    }
    cin >> n;

    // Insert: probe forward until a free slot
    while (n--) {
        // Search: stop at the key or an empty slot
        cin >> k;
        int i = 0;
        while (i < M && t[(k + i) % M] != -1) {
            i++;
        }
        if (i == M) {
            cout << "Table full\n";
        } else {
            t[(k + i) % M] = k;
            cout << k << " -> slot " << (k + i) % M << " after " << i
                 << " probes\n";
        }
    }
    cin >> k;
    int i = 0;
    while (i < M && t[(k + i) % M] != -1 && t[(k + i) % M] != k) {
        i++;
    }
    if (i < M && t[(k + i) % M] == k) {
        cout << k << " found at " << (k + i) % M << endl;
    } else {
        cout << "Not found\n";
    }
}
