// Assignment 4, Problem 1: Medical clinic - first come, first served
// Patients wait in a queue (linked list). Doctors are assigned in turn.

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node *next;
};

Node *front = NULL, *rear = NULL;

// Add patient at the rear
void checkIn(string name) {
    Node *n = new Node;
    n->name = name;
    n->next = NULL;
    if (rear == NULL) {
        front = n;
    } else {
        rear->next = n;
    }
    rear = n;
    cout << name << " checked in\n";
}

int main() {
    int doctors, ch, turn = 0;
    cin >> doctors;
    if (doctors < 1) {
        return 0;
    }
    cout << "MENU: 1.CheckIn(name) 2.AssignNext 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            string name;
            cin >> name;
            checkIn(name);
        } else if (ch == 2) {
            if (front == NULL) {
                cout << "No patients waiting\n";
                continue;
            }
            // Front patient goes to the next doctor
            cout << front->name << " -> Doctor " << turn + 1 << endl;
            turn = (turn + 1) % doctors;
            Node *temp = front;
            front = front->next;
            if (front == NULL) {
                rear = NULL;
            }
            delete temp;
        }
    }
    return 0;
}
