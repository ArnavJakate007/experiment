// Assignment 11, Problem 3: Collision resolution using linked lists
// Hash function: key % 7. Every slot holds a linked list (chain).
// Keys that collide are added to the same chain.

#include <iostream>
using namespace std;

const int SIZE = 7;

struct Node {
    int key;
    Node *next;
};

Node *table[SIZE]; // head of each chain

// Add the key at the end of its chain
void insert(int key) {
    Node *n = new Node;
    n->key = key;
    n->next = NULL;
    int slot = key % SIZE;
    if (table[slot] == NULL) {
        table[slot] = n;
    } else {
        cout << "Collision at slot " << slot << " for " << key << endl;
        Node *p = table[slot];
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = n;
    }
}

// Walk the chain of the key's slot
void search(int key) {
    int slot = key % SIZE;
    int steps = 0;
    for (Node *p = table[slot]; p != NULL; p = p->next) {
        steps++;
        if (p->key == key) {
            cout << key << " found in slot " << slot << " after " << steps
                 << " steps\n";
            return;
        }
    }
    cout << key << " not found\n";
}

void display() {
    for (int i = 0; i < SIZE; i++) {
        cout << i << ":";
        for (Node *p = table[i]; p != NULL; p = p->next) {
            cout << " -> " << p->key;
        }
        cout << endl;
    }
}

int main() {
    int n, key;
    for (int i = 0; i < SIZE; i++) {
        table[i] = NULL;
    }
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> key;
        insert(key);
    }
    display();
    cin >> key;
    search(key);
    return 0;
}
