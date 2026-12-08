// Assignment 3, Problem 1: Stock price tracker (stack using linked list)

#include <iostream>
using namespace std;

struct Node {
    int price;
    Node *next;
};

// Top of the stack is the head of the list
Node *top = NULL;

bool isEmpty() {
    return top == NULL;
}

void record(int p) {
    Node *n = new Node;
    n->price = p;
    n->next = top;
    top = n;
}

int main() {
    int ch, p;
    cout << "MENU: 1.Record(price) 2.Remove 3.Latest 4.IsEmpty 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> p;
            record(p);
            cout << "Recorded " << p << endl;
        } else if (ch == 2) {
            if (isEmpty()) {
                cout << "Empty\n";
            } else {
                Node *d = top;
                cout << "Removed " << d->price << endl;
                top = top->next;
                delete d;
            }
        } else if (ch == 3) {
            if (isEmpty()) {
                cout << "Empty\n";
            } else {
                cout << "Latest " << top->price << endl;
            }
        } else if (ch == 4) {
            if (isEmpty()) {
                cout << "Yes, empty" << endl;
            } else {
                cout << "Not empty" << endl;
            }
        }
    }
    return 0;
}
