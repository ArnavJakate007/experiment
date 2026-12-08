// Problem 2.4: Cricket and Football sets (linked lists)
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int roll;
    Node *next;
};

// Add at the end of the list
void add(Node *&head, int roll) {
    Node *node = new Node{roll, NULL};
    if (head == NULL) {
        head = node;
        return;
    }
    Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = node;
}

// Is this roll number in the list?
bool contains(Node *head, int roll) {
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        if (temp->roll == roll) {
            return true;
        }
    }
    return false;
}

int main() {
    Node *cricket = NULL;
    Node *football = NULL;
    int total, m, n, roll, both = 0;
    cin >> total >> m;
    for (int i = 0; i < m; i++) {
        cin >> roll;
        add(cricket, roll);
    }
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> roll;
        add(football, roll);
    }
    cout << "Both:";
    for (Node *temp = cricket; temp != NULL; temp = temp->next) {
        if (contains(football, temp->roll)) {
            cout << " " << temp->roll;
            both++;
        }
    }
    cout << "\nOnly one:";
    for (Node *temp = cricket; temp != NULL; temp = temp->next) {
        if (!contains(football, temp->roll)) {
            cout << " " << temp->roll;
        }
    }
    for (Node *temp = football; temp != NULL; temp = temp->next) {
        if (!contains(cricket, temp->roll)) {
            cout << " " << temp->roll;
        }
    }
    cout << "\nNeither: " << total - (m + n - both) << endl;
}
