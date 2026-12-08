// Assignment 2, Problem 5: Binary numbers with doubly linked list: 1's, 2's complement, addition

#include <iostream>
using namespace std;

struct Node {
    int bit;
    Node *prev, *next;
};

struct Number {
    Node *head;
    Node *tail;
};

// Used while reading a number
void addBack(Number &num, int bit) {
    Node *node = new Node{bit, num.tail, NULL};
    if (num.tail == NULL) {
        num.head = node;
    } else {
        num.tail->next = node;
    }
    num.tail = node;
}

// Used while building results right to left
void addFront(Number &num, int bit) {
    Node *node = new Node{bit, NULL, num.head};
    if (num.head == NULL) {
        num.tail = node;
    } else {
        num.head->prev = node;
    }
    num.head = node;
}

void show(Number num) {
    for (Node *temp = num.head; temp != NULL; temp = temp->next) {
        cout << temp->bit;
    }
    cout << endl;
}

int main() {
    char first[100], second[100];
    cin >> first >> second;
    Number a = {NULL, NULL}, b = {NULL, NULL}, ones = {NULL, NULL};
    Number twos = {NULL, NULL}, sum = {NULL, NULL};
    for (int i = 0; first[i] != '\0'; i++) {
        addBack(a, first[i] - '0');
    }
    for (int i = 0; second[i] != '\0'; i++) {
        addBack(b, second[i] - '0');
    }
    for (Node *temp = a.head; temp != NULL; temp = temp->next) {
        addBack(ones, 1 - temp->bit);
    }

    // 2's complement: add 1 to the 1's complement
    int carry = 1;
    for (Node *temp = ones.tail; temp != NULL; temp = temp->prev) {
        int total = temp->bit + carry;
        addFront(twos, total % 2);
        carry = total / 2;
    }

    // Add the two numbers from right to left
    carry = 0;
    Node *p = a.tail;
    Node *q = b.tail;
    while (p != NULL || q != NULL || carry != 0) {
        int total = carry;
        if (p != NULL) {
            total += p->bit;
            p = p->prev;
        }
        if (q != NULL) {
            total += q->bit;
            q = q->prev;
        }
        addFront(sum, total % 2);
        carry = total / 2;
    }
    cout << "1's: ";
    show(ones);
    cout << "2's: ";
    show(twos);
    cout << "Sum: ";
    show(sum);
}
