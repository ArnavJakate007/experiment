// Problem 11.4: Store and retrieve student records by roll number
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct S {
    int roll;
    string name;
    float marks;
    S *next;
};

S *t[11];

// Search the chain for this roll number
S *get(int r) {
    for (S *p = t[r % 11]; p; p = p->next) {
        if (p->roll == r) {
            return p;
        }
    }
    return 0;
}

int main() {
    int ch, r;
    cout << "MENU: 1.Store(roll name marks) 2.Retrieve(roll) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        cin >> r;
        if (r < 0) {
            continue;
        }
        S *p = get(r);
        if (ch == 1) {
            string n;
            float m;
            cin >> n >> m;
            if (p) {
                p->name = n;
                p->marks = m;
            } else {
                t[r % 11] = new S{r, n, m, t[r % 11]};
            }
        } else if (p) {
            cout << p->roll << " " << p->name << " " << p->marks << endl;
        } else {
            cout << "Not found\n";
        }
    }
}
