// Problem 2.7: Bubble sort on a doubly linked list
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int d;
    Node *prev, *next;
};

int main() {
    Node *h = NULL, *t = NULL;
    int n, x;
    cin >> n;
    while (n--) {
        cin >> x;
        Node *p = new Node{x, t, 0};
        if (t) {
            t->next = p;
        } else {
            h = p;
        }
        t = p;
    }
    Node *last = NULL;
    bool did = h != 0;
    int pass = 0;

    // Each pass pushes the largest remaining value to the end
    while (did) {
        did = false;
        Node *p;
        for (p = h; p->next != last; p = p->next) {
            if (p->d > p->next->d) {
                swap(p->d, p->next->d);
                did = true;
            }
        }
        last = p;
        cout << "Pass " << ++pass << ":";
        for (Node *q = h; q; q = q->next) {
            cout << " " << q->d;
        }
        cout << endl;
    }
}
