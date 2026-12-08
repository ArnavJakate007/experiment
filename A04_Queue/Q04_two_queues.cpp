// Assignment 4, Problem 4: Two queues in one array
// Queue 0 uses a[0..4], queue 1 uses a[5..9]

#include <iostream>
using namespace std;

const int SIZE = 5; // capacity of each queue
int a[2 * SIZE];
int front[2] = {0, SIZE}; // index of first element
int rear[2] = {0, SIZE};  // index where next element goes

void add(int q, int x) {
    if (rear[q] == (q + 1) * SIZE) {
        cout << "Full\n";
        return;
    }
    a[rear[q]] = x;
    rear[q]++;
}

void del(int q) {
    if (front[q] == rear[q]) {
        cout << "Empty\n";
        return;
    }
    cout << "Deleted " << a[front[q]] << endl;
    front[q]++;
    // Queue became empty: reset to the start of its part
    if (front[q] == rear[q]) {
        front[q] = q * SIZE;
        rear[q] = q * SIZE;
    }
}

void display(int q) {
    cout << "Q" << q << ":";
    for (int i = front[q]; i < rear[q]; i++) {
        cout << " " << a[i];
    }
    cout << endl;
}

int main() {
    int ch, q, x;
    cout << "MENU: 1.Add(queue value) 2.Delete(queue) 3.Display(queue) 0.Exit\n";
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
            add(q, x);
        } else if (ch == 2) {
            del(q);
        } else {
            display(q);
        }
    }
    return 0;
}
