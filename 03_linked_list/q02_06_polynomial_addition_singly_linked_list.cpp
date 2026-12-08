// Problem 2.6: Polynomial addition (singly linked list)
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int coeff, power;
    Node *next;
};

// Add a term at the end
void add(Node *&head, int coeff, int power) {
    Node *node = new Node{coeff, power, NULL};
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

void readPoly(Node *&head) {
    int terms, coeff, power;
    cin >> terms;
    for (int i = 0; i < terms; i++) {
        cin >> coeff >> power;
        add(head, coeff, power);
    }
}

void show(Node *head) {
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        cout << temp->coeff << "x^" << temp->power;
        if (temp->next != NULL) {
            cout << " + ";
        }
    }
    cout << endl;
}

int main() {
    Node *a = NULL;
    Node *b = NULL;
    Node *sum = NULL;
    readPoly(a);
    readPoly(b);
    show(a);
    show(b);

    // Higher power goes first; equal powers are added
    while (a != NULL && b != NULL) {
        if (a->power > b->power) {
            add(sum, a->coeff, a->power);
            a = a->next;
        } else if (b->power > a->power) {
            add(sum, b->coeff, b->power);
            b = b->next;
        } else {
            add(sum, a->coeff + b->coeff, a->power);
            a = a->next;
            b = b->next;
        }
    }
    while (a != NULL) {
        add(sum, a->coeff, a->power);
        a = a->next;
    }
    while (b != NULL) {
        add(sum, b->coeff, b->power);
        b = b->next;
    }
    cout << "Sum: ";
    show(sum);
}
