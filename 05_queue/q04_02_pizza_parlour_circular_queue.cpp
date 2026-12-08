// Problem 4.2: Pizza parlour (circular queue)
// Difficulty: Medium

#include <iostream>
using namespace std;

int main() {
    int n, q[100], front = 0, count = 0, ch, id;
    cin >> n;
    if (n < 1 || n > 100) {
        return 0;
    }
    cout << "MENU: 1.Order(id) 2.Serve 3.Show 0.Exit\n";

    // (front + count) % n is the next free slot
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> id;
            if (count == n) {
                cout << "Orders full, " << id << " rejected\n";
            } else {
                q[(front + count) % n] = id;
                count++;
            }
        } else if (ch == 2) {
            if (!count) {
                cout << "No orders\n";
            } else {
                cout << "Served " << q[front] << endl;
                front = (front + 1) % n;
                count--;
            }
        } else {
            cout << "Pending:";
            for (int i = 0; i < count; i++) {
                cout << " " << q[(front + i) % n];
            }
            cout << endl;
        }
    }
}
