// Assignment 2, Problem 7: Bubble sort using a doubly linked list

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
};

Node *head = NULL, *tail = NULL;

// Add a value at the end of the list
void addEnd(int x) {
    Node *n = new Node;
    n->data = x;
    n->prev = tail;
    n->next = NULL;
    if (tail == NULL) {
        head = n;
    } else {
        tail->next = n;
    }
    tail = n;
}

void display() {
    for (Node *p = head; p != NULL; p = p->next) {
        cout << " " << p->data;
    }
    cout << endl;
}

int main() {
    int n, x;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> x;
        addEnd(x);
    }
    if (head == NULL) {
        return 0;
    }

    // Each pass pushes the largest value to the end.
    // Stop when a pass makes no swap.
    Node *last = NULL; // nodes from here onward are already sorted
    bool swapped = true;
    int pass = 0;
    while (swapped) {
        swapped = false;
        Node *p = head;
        while (p->next != last) {
            if (p->data > p->next->data) {
                int t = p->data;
                p->data = p->next->data;
                p->next->data = t;
                swapped = true;
            }
            p = p->next;
        }
        last = p;
        pass++;
        cout << "Pass " << pass << ":";
        display();
    }
    return 0;
}
