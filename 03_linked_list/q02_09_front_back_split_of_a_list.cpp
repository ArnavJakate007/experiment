// Problem 2.9: Front-back split of a list
// Difficulty: Easy

#include <iostream>
using namespace std;

struct Node {
    int d;
    Node *next;
};

// Slow moves 1 step, fast moves 2
void split(Node *h, Node *&f, Node *&b) {
    f = h;
    b = 0;
    if (!h || !h->next) {
        return;
    }
    Node *slow = h, *fast = h->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    b = slow->next;
    slow->next = 0;
}

void show(Node *h) {
    cout << "{";
    for (; h; h = h->next) {
        cout << h->d;
        if (h->next) {
            cout << ",";
        }
    }
    cout << "}";
}

int main() {
    int v[] = {2, 3, 5, 7, 11};
    for (int len = 0; len <= 5; len++) {
        Node *h = NULL;
        for (int i = len - 1; i >= 0; i--) {
            h = new Node{v[i], h};
        }
        Node *f, *b;
        split(h, f, b);
        cout << "len " << len << ": ";
        show(f);
        cout << " ";
        show(b);
        cout << endl;
    }
}
