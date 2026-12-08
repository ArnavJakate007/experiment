// Assignment 12, Problem 2: Chaining WITH replacement (MOD hash)

#include <iostream>
#include <string>
using namespace std;
const int M = 10;

struct Faculty {
    int id;
    string name;
    int chain;
};

Faculty t[M];

// Next empty slot after p
int freeFrom(int p) {
    for (int i = 1; i < M; i++) {
        int s = (p + i) % M;
        if (t[s].id == -1) {
            return s;
        }
    }
    return -1;
}

// If an outsider holds the home slot, move it out
void insert(int id, string name) {
    int h = id % M;
    if (t[h].id == -1) {
        t[h].id = id;
        t[h].name = name;
        return;
    }
    int f = freeFrom(h);
    if (f == -1) {
        cout << "Full\n";
        return;
    }
    if (t[h].id % M == h) {
        t[f].id = id;
        t[f].name = name;
        int s = h;
        while (t[s].chain != -1) {
            s = t[s].chain;
        }
        t[s].chain = f;
    } else {
        int prev = t[h].id % M;
        while (t[prev].chain != h) {
            prev = t[prev].chain;
        }
        t[f] = t[h];
        t[prev].chain = f;
        t[h].id = id;
        t[h].name = name;
        t[h].chain = -1;
    }
}

int main() {
    int n, id;
    string name;
    for (int i = 0; i < M; i++) {
        t[i].id = -1;    // -1 means empty slot
        t[i].chain = -1; // -1 means end of chain
    }
    cin >> n;
    while (n--) {
        cin >> id >> name;
        insert(id, name);
    }
    cout << "slot id name chain\n";
    for (int i = 0; i < M; i++) {
        if (t[i].id != -1) {
            cout << i << " " << t[i].id << " " << t[i].name << " " << t[i].chain
                 << endl;
        }
    }
    cin >> id;
    int s = id % M;
    if (t[s].id != -1 && t[s].id % M == id % M) {
        for (; s != -1; s = t[s].chain) {
            if (t[s].id == id) {
                cout << "Found " << t[s].name << " at " << s << endl;
                return 0;
            }
        }
    }
    cout << "Not found\n";
}
