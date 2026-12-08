// Problem 2.8: Doubly linked list: all insert and delete cases
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int d;
    Node *prev, *next;
};

Node *head = NULL;

// Handles empty list, front, middle and end
void insert(int pos, int v) {
    Node *n = new Node{v, 0, 0};
    if (!head || pos <= 1) {
        n->next = head;
        if (head) {
            head->prev = n;
        }
        head = n;
        return;
    }
    Node *p = head;
    for (int i = 1; i < pos - 1 && p->next; i++) {
        p = p->next;
    }
    n->next = p->next;
    n->prev = p;
    if (p->next) {
        p->next->prev = n;
    }
    p->next = n;
}

// Fix both neighbours, or head if deleting the first node
void del(int v) {
    Node *p = head;
    while (p && p->d != v) {
        p = p->next;
    }
    if (!p) {
        cout << "Not found\n";
        return;
    }
    if (p->prev) {
        p->prev->next = p->next;
    } else {
        head = p->next;
    }
    if (p->next) {
        p->next->prev = p->prev;
    }
    delete p;
}

void show() {
    Node *last = NULL;
    cout << "Forward:";
    for (Node *p = head; p; p = p->next) {
        cout << " " << p->d;
        last = p;
    }
    cout << " | Backward:";
    for (Node *p = last; p; p = p->prev) {
        cout << " " << p->d;
    }
    cout << endl;
}

int main() {
    int ch, a, b;
    cout << "MENU: 1.Insert(pos value) 2.Delete(value) 3.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> a >> b;
            insert(a, b);
        } else if (ch == 2) {
            cin >> a;
            del(a);
        } else if (ch == 3) {
            show();
        }
    }
}
