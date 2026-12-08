// Problem 11.2 / 11.3: Separate chaining (collision handling with linked lists)
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int k;
    Node *next;
};

Node *table[7];

// Walk the chain of this slot
bool search(int key) {
    for (Node *temp = table[key % 7]; temp != NULL; temp = temp->next) {
        if (temp->k == key) {
            return true;
        }
    }
    return false;
}

// Add at the end of the chain
void insert(int key) {
    if (search(key)) {
        return;
    }
    Node *node = new Node{key, NULL};
    int slot = key % 7;
    if (table[slot] == NULL) {
        table[slot] = node;
        return;
    }
    Node *temp = table[slot];
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = node;
}

void removeKey(int key) {
    if (!search(key)) {
        return;
    }
    int slot = key % 7;
    if (table[slot]->k == key) {
        table[slot] = table[slot]->next;
    } else {
        Node *temp = table[slot];
        while (temp->next->k != key) {
            temp = temp->next;
        }
        temp->next = temp->next->next;
    }
    cout << "Deleted " << key << endl;
}

void show() {
    for (int i = 0; i < 7; i++) {
        cout << i << ":";
        for (Node *temp = table[i]; temp != NULL; temp = temp->next) {
            cout << " " << temp->k;
        }
        cout << endl;
    }
}

int main() {
    int ch, key;
    cout << "MENU: 1.Insert 2.Search 3.Delete 4.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 4) {
            show();
            continue;
        }
        cin >> key;
        if (key < 0) {
            continue;
        }
        if (ch == 1) {
            insert(key);
        } else if (ch == 2) {
            if (search(key)) {
                cout << key << " found" << endl;
            } else {
                cout << key << " not found" << endl;
            }
        } else if (ch == 3) {
            removeKey(key);
        }
    }
}
