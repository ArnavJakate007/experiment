// Problem 4.4: Two queues in one array
// Difficulty: Medium

#include <iostream>
using namespace std;

// Capacity of each queue
const int H = 5;
int a[2 * H], f[2] = {0, H}, r[2] = {0, H};

int main() {
    int ch, q, x;
    cout
        << "MENU: 1.Add(queue value) 2.Delete(queue) 3.Display(queue) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        cin >> q;
        if (ch == 1) {
            cin >> x;
        }
        if (q < 0 || q > 1) {
            cout << "Queue is 0 or 1\n";
            continue;
        }
        if (ch == 1) {
            if (r[q] == (q + 1) * H) {
                cout << "Full\n";
            } else {
                a[r[q]++] = x;
            }
        } else if (ch == 2) {
            if (f[q] == r[q]) {
                cout << "Empty\n";
            } else {
                cout << "Deleted " << a[f[q]++] << endl;
                if (f[q] == r[q]) {
                    f[q] = r[q] = q * H;
                }
            }
        } else {
            cout << "Q" << q << ":";
            for (int i = f[q]; i < r[q]; i++) {
                cout << " " << a[i];
            }
            cout << endl;
        }
    }
}
