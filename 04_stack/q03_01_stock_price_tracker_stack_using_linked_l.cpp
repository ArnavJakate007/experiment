// Problem 3.1: Stock price tracker (stack using linked list)
// Difficulty: Easy

#include <iostream>
using namespace std;

struct Node {
    int price;
    Node *next;
};

// Top of the stack is the head of the list
struct Stack {
    Node *top = NULL;

    bool isEmpty() {
        return !top;
    }

    void record(int p) {
        top = new Node{p, top};
    }

    bool latest(int &p) {
        if (isEmpty()) {
            return false;
        }
        p = top->price;
        return true;
    }

    bool remove(int &p) {
        if (!latest(p)) {
            return false;
        }
        Node *d = top;
        top = top->next;
        delete d;
        return true;
    }
};

int main() {
    Stack s;
    int ch, p;
    cout << "MENU: 1.Record(price) 2.Remove 3.Latest 4.IsEmpty 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> p;
            s.record(p);
            cout << "Recorded " << p << endl;
        } else if (ch == 2) {
            if (s.remove(p)) {
                cout << "Removed " << p << endl;
            } else {
                cout << "Empty\n";
            }
        } else if (ch == 3) {
            if (s.latest(p)) {
                cout << "Latest " << p << endl;
            } else {
                cout << "Empty\n";
            }
        } else if (ch == 4) {
            if (s.isEmpty()) {
                cout << "Yes, empty" << endl;
            } else {
                cout << "Not empty" << endl;
            }
        }
    }
}
