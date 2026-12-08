// Assignment 2, Problem 2: Galaxy Multiplex ticket booking
// 8 rows x 8 seats. Each row is a doubly circular linked list.
// head[] array stores the first seat of every row.

#include <iostream>
#include <cstdlib>
using namespace std;

struct Seat {
    int no;
    bool booked;
    Seat *prev, *next;
};

Seat *head[8];

// Create 8 circular rows; some seats are booked randomly
void build() {
    srand(1);
    for (int r = 0; r < 8; r++) {
        head[r] = NULL;
        for (int s = 1; s <= 8; s++) {
            Seat *seat = new Seat;
            seat->no = s;
            seat->booked = (rand() % 4 == 0);
            if (head[r] == NULL) {
                head[r] = seat;
                seat->next = seat;
                seat->prev = seat;
            } else {
                Seat *last = head[r]->prev;
                last->next = seat;
                seat->prev = last;
                seat->next = head[r];
                head[r]->prev = seat;
            }
        }
    }
}

// Go round the row once looking for seat number s (row is 1 to 8)
Seat *findSeat(int row, int s) {
    Seat *temp = head[row - 1];
    do {
        if (temp->no == s) {
            return temp;
        }
        temp = temp->next;
    } while (temp != head[row - 1]);
    return NULL;
}

// X means booked
void show() {
    for (int r = 0; r < 8; r++) {
        cout << "Row " << r + 1 << ":";
        Seat *temp = head[r];
        do {
            if (temp->booked) {
                cout << "  X";
            } else {
                cout << "  " << temp->no;
            }
            temp = temp->next;
        } while (temp != head[r]);
        cout << endl;
    }
}

int main() {
    build();
    int ch, row, count, s;
    cout << "MENU: 1.Show 2.Book(row count seats) 3.Cancel(row seat) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            show();
        } else if (ch == 2) {
            // Read all seat numbers first
            cin >> row >> count;
            int seats[8];
            for (int i = 0; i < count; i++) {
                cin >> s;
                if (i < 8) {
                    seats[i] = s;
                }
            }
            // Check every seat is valid and free
            bool ok = (row >= 1 && row <= 8 && count >= 1 && count <= 8);
            for (int i = 0; ok && i < count; i++) {
                Seat *seat = findSeat(row, seats[i]);
                if (seat == NULL || seat->booked) {
                    ok = false;
                }
            }
            // Book them all
            if (ok) {
                for (int i = 0; i < count; i++) {
                    findSeat(row, seats[i])->booked = true;
                }
                cout << "Booked\n";
            } else {
                cout << "Booking failed\n";
            }
        } else if (ch == 3) {
            cin >> row >> s;
            Seat *seat = NULL;
            if (row >= 1 && row <= 8) {
                seat = findSeat(row, s);
            }
            if (seat != NULL && seat->booked) {
                seat->booked = false;
                cout << "Cancelled\n";
            } else {
                cout << "No such booking\n";
            }
        }
    }
    return 0;
}
