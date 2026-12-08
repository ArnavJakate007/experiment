// Problem 4.1: Medical clinic: first come, first served
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node *next;
};

int main() {
    int d, ch, turn = 0;
    Node *f = NULL, *r = NULL;
    cin >> d;
    if (d < 1) {
        return 0;
    }
    cout << "MENU: 1.CheckIn(name) 2.AssignNext 0.Exit\n";

    // Patients leave in arrival order; doctors rotate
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
            cout << s << " checked in\n";
        } else if (ch == 2) {
            if (!f) {
                cout << "No patients waiting\n";
                continue;
            }
            cout << f->name << " -> Doctor " << turn + 1 << endl;
            turn = (turn + 1) % d;
            Node *x = f;
            f = f->next;
            if (!f) {
                r = 0;
            }
            delete x;
        }
    }
}
