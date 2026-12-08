// Problem 4.5: Call center (queue using linked list)
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct Call {
    int id;
    string who;
    Call *next;
};

Call *front = NULL;
Call *rear = NULL;
int nextId = 1;

// New calls join at the rear
void enqueue(string who) {
    Call *call = new Call{nextId++, who, NULL};
    if (rear == NULL) {
        front = call;
    } else {
        rear->next = call;
    }
    rear = call;
    cout << "Call " << call->id << " from " << who << " queued\n";
}

// Agents take from the front
void dequeue() {
    if (front == NULL) {
        cout << "No calls, waiting...\n";
        return;
    }
    cout << "Agent handles call " << front->id << " (" << front->who << ")\n";
    Call *done = front;
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    delete done;
}

int main() {
    int ch;
    cout << "MENU: 1.NewCall(name) 2.AgentTakesCall 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            string who;
            cin >> who;
            enqueue(who);
        } else {
            dequeue();
        }
    }
}
