// Problem 4.3: Passenger queue at a ticket agent
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node *next;
};

int main() {
    Node *f = NULL, *r = NULL;
    int count = 0, ch;
    cout << "MENU: 1.Add(name) 2.Front 3.Remove 0.Exit\n";

    // Add at rear, remove from front
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            string s;
            cin >> s;
            Node *n = new Node{s, 0};
            if (r) {
                r->next = n;
            } else {
                f = n;
            }
            r = n;
            count++;
        } else if (ch == 2) {
            if (f) {
                cout << "Front: " << f->name << endl;
            } else {
                cout << "Front: none" << endl;
            }
        } else if (ch == 3) {
            if (!f) {
                cout << "Queue empty\n";
                continue;
            }
            cout << "Removed " << f->name << endl;
            Node *x = f;
            f = f->next;
            if (!f) {
                r = 0;
            }
            delete x;
            count--;
        }
    }
    cout << "Passengers left: " << count << endl;
}
