// Assignment 12, Problem 4: Student database: insert, search, delete with hashing

#include <iostream>
#include <string>
using namespace std;
const int M = 11;

// DELETED keeps probe sequences unbroken
enum State { EMPTY, USED, DELETED };

struct Student {
    int roll;
    string name;
    State st;
};

Student t[M];

// Stop only at a truly EMPTY slot
int find(int r) {
    for (int i = 0; i < M; i++) {
        int s = (r + i) % M;
        if (t[s].st == EMPTY) {
            return -1;
        }
        if (t[s].st == USED && t[s].roll == r) {
            return s;
        }
    }
    return -1;
}

int main() {
    int ch, r;
    for (int i = 0; i < M; i++) {
        t[i].st = EMPTY;
    }
    cout << "MENU: 1.Insert(roll name) 2.Search(roll) 3.Delete(roll) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        cin >> r;
        string name;
        if (ch == 1) {
            cin >> name;
        }
        if (r < 0) {
            continue;
        }
        int s = find(r);
        if (ch == 1) {
            if (s >= 0) {
                cout << "Duplicate\n";
                continue;
            }
            int i = 0;
            while (i < M && t[(r + i) % M].st == USED) {
                i++;
            }
            if (i == M) {
                cout << "Full\n";
            } else {
                int s2 = (r + i) % M;
                t[s2].roll = r;
                t[s2].name = name;
                t[s2].st = USED;
                cout << r << " stored at " << (r + i) % M << endl;
            }
        } else if (s < 0) {
            cout << r << " not found\n";
        } else if (ch == 2) {
            cout << t[s].name << " at " << s << endl;
        } else {
            t[s].st = DELETED;
            cout << "Deleted " << r << endl;
        }
    }
}
