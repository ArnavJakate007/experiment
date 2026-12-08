// Problem 2.2: Galaxy Multiplex booking (doubly circular linked list)
// Difficulty: Hard

#include <iostream>
#include <cstdlib>
using namespace std;

struct Seat {
    int no;
    bool booked;
    Seat *prev, *next;
};

Seat *head[8];

// Create 8 circular rows; some seats start booked
void build() {
    srand(1);
    for (int r = 0; r < 8; r++) {
        for (int s = 1; s <= 8; s++) {
            Seat *n = new Seat{s, rand() % 4 == 0, 0, 0};
            if (!head[r]) {
                head[r] = n;
                n->next = n->prev = n;
            } else {
                Seat *last = head[r]->prev;
                last->next = n;
                n->prev = last;
                n->next = head[r];
                head[r]->prev = n;
            }
        }
    }
}

// Walk one full circle looking for seat s
Seat *find(int r, int s) {
    Seat *t = head[r - 1];
    do {
        if (t->no == s) {
            return t;
        }
        t = t->next;
    } while (t != head[r - 1]);
    return 0;
}

void show() {
    for (int r = 0; r < 8; r++) {
        cout << "Row " << r + 1 << ":";
        Seat *t = head[r];
        do {
            if (t->booked) {
                cout << "  X";
            } else {
                cout << "  " << t->no;
            }
            t = t->next;
        } while (t != head[r]);
        cout << endl;
    }
}

int main() {
    build();
    int ch, r, k, s;
    cout << "MENU: 1.Show 2.Book(row count seats) 3.Cancel(row seat) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            show();

        // Book only if every requested seat is valid and free
        } else if (ch == 2) {
            cin >> r >> k;
            int q[8];
            bool ok = r >= 1 && r <= 8 && k >= 1 && k <= 8;
            for (int i = 0; i < k; i++) {
                cin >> s;
                if (i < 8) {
                    q[i] = s;
                }
                if (ok) {
                    Seat *t = find(r, s);
                    if (!t || t->booked) {
                        ok = false;
                    }
                }
            }
            if (ok) {
                for (int i = 0; i < k; i++) {
                    find(r, q[i])->booked = true;
                }
                cout << "Booked\n";
            } else {
                cout << "Booking failed\n";
            }
        } else if (ch == 3) {
            cin >> r >> s;
            Seat *t = NULL;
            if (r >= 1 && r <= 8) {
                t = find(r, s);
            }
            if (t && t->booked) {
                t->booked = false;
                cout << "Cancelled\n";
            } else {
                cout << "No such booking\n";
            }
        }
    }
}
