// Assignment 2, Problem 9: Front-back split of a list
// Odd length: the extra element goes in the front list.

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
};

// Count nodes, then cut after the first (count + 1) / 2 nodes
void frontBackSplit(Node *head, Node *&front, Node *&back) {
    int count = 0;
    for (Node *p = head; p != NULL; p = p->next) {
        count++;
    }
    front = head;
    back = NULL;
    if (count < 2) {
        return; // 0 or 1 node: everything stays in front
    }
    int frontSize = (count + 1) / 2;
    Node *p = head;
    for (int i = 1; i < frontSize; i++) {
        p = p->next;
    }
    back = p->next;
    p->next = NULL;
}

void show(Node *head) {
    cout << "{";
    for (Node *p = head; p != NULL; p = p->next) {
        cout << p->data;
        if (p->next != NULL) {
            cout << ",";
        }
    }
    cout << "}";
}

int main() {
    int values[] = {2, 3, 5, 7, 11};

    // Test every length from 0 to 5
    for (int len = 0; len <= 5; len++) {
        // Build the list from the first len values
        Node *head = NULL;
        for (int i = len - 1; i >= 0; i--) {
            Node *n = new Node;
            n->data = values[i];
            n->next = head;
            head = n;
        }
        Node *front, *back;
        frontBackSplit(head, front, back);
        cout << "len " << len << ": ";
        show(front);
        cout << " ";
        show(back);
        cout << endl;
    }
    return 0;
}
