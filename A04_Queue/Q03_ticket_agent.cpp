// Assignment 4, Problem 3: Passenger queue at a ticket agent (linked list)

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node *next;
};

Node *front = NULL, *rear = NULL;
int count = 0;

// Insert at rear
void addPassenger(string name) {
    Node *n = new Node;
    n->name = name;
    n->next = NULL;
    if (rear == NULL) {
        front = n;
    } else {
        rear->next = n;
    }
    rear = n;
    count++;
}

// Remove from front
void removePassenger() {
    if (front == NULL) {
        cout << "Queue empty\n";
        return;
    }
    cout << "Removed " << front->name << endl;
    Node *temp = front;
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    delete temp;
    count--;
}

int main() {
    int ch;
    cout << "MENU: 1.Add(name) 2.Front 3.Remove 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            string name;
            cin >> name;
            addPassenger(name);
        } else if (ch == 2) {
            if (front != NULL) {
                cout << "Front: " << front->name << endl;
            } else {
                cout << "Front: none" << endl;
            }
        } else if (ch == 3) {
            removePassenger();
        }
    }
    cout << "Passengers left: " << count << endl;
    return 0;
}
