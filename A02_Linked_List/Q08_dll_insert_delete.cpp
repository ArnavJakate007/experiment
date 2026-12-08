// Assignment 2, Problem 8: Doubly linked list - insert and delete (all cases)

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
};

Node *head = NULL;

// Insert at a position: covers empty list, beginning, middle and end
void insert(int pos, int x) {
    Node *n = new Node;
    n->data = x;
    n->prev = NULL;
    n->next = NULL;

    // Empty list or position 1: insert at beginning
    if (head == NULL || pos <= 1) {
        n->next = head;
        if (head != NULL) {
            head->prev = n;
        }
        head = n;
        return;
    }

    // Go to the node before the position (or the last node)
    Node *p = head;
    for (int i = 1; i < pos - 1 && p->next != NULL; i++) {
        p = p->next;
    }
    n->next = p->next;
    n->prev = p;
    if (p->next != NULL) {
        p->next->prev = n;
    }
    p->next = n;
}

// Delete a value: covers first, middle and last node
void del(int x) {
    Node *p = head;
    while (p != NULL && p->data != x) {
        p = p->next;
    }
    if (p == NULL) {
        cout << "Not found\n";
        return;
    }
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        head = p->next; // deleting the first node
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    }
    delete p;
}

// Print forward, then backward using prev links
void show() {
    Node *last = NULL;
    cout << "Forward:";
    for (Node *p = head; p != NULL; p = p->next) {
        cout << " " << p->data;
        last = p;
    }
    cout << " | Backward:";
    for (Node *p = last; p != NULL; p = p->prev) {
        cout << " " << p->data;
    }
    cout << endl;
}

int main() {
    int ch, pos, x;
    cout << "MENU: 1.Insert(pos value) 2.Delete(value) 3.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> pos >> x;
            insert(pos, x);
        } else if (ch == 2) {
            cin >> x;
            del(x);
        } else if (ch == 3) {
            show();
        }
    }
    return 0;
}
