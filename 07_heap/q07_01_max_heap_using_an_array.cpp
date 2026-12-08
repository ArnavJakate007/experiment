// Problem 7.1: Max heap using an array
// Difficulty: Medium

#include <iostream>
using namespace std;
int h[100], n = 0;

// Sift up: swap with parent while larger
void up(int i) {
    while (i && h[(i - 1) / 2] < h[i]) {
        swap(h[i], h[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Sift down: swap with the larger child
void down(int i) {
    while (true) {
        int b = i, l = 2 * i + 1, r = l + 1;
        if (l < n && h[l] > h[b]) {
            b = l;
        }
        if (r < n && h[r] > h[b]) {
            b = r;
        }
        if (b == i) {
            return;
        }
        swap(h[i], h[b]);
        i = b;
    }
}

int main() {
    int ch, x;
    cout << "MENU: 1.Insert(x) 2.DeleteRoot 3.Display 4.Max 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> x;
            if (n == 100) {
                cout << "Full\n";
            } else {
                h[n] = x;
                up(n++);
            }
        } else if (ch == 2) {
            if (!n) {
                cout << "Empty\n";
            } else {
                cout << "Deleted " << h[0] << endl;
                h[0] = h[--n];
                down(0);
            }
        } else if (ch == 3) {
            cout << "Heap:";
            for (int i = 0; i < n; i++) {
                cout << " " << h[i];
            }
            cout << endl;
        } else if (ch == 4) {
            if (n) {
                cout << "Max " << h[0] << endl;
            } else {
                cout << "Empty\n";
            }
        }
    }
}
