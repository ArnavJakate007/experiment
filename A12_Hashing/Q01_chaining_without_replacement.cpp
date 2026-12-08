// Assignment 12, Problem 1: Chaining WITHOUT replacement (division hash)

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

// First record that belongs to home address h
int firstOfHome(int h) {
    for (int i = 0; i < M; i++) {
        int s = (h + i) % M;
        if (t[s].id != -1 && t[s].id % M == h) {
            return s;
        }
    }
    return -1;
}

// Place in the next free slot and link it to its chain
void insert(int id, string name) {
    int h = id % M, i = 0;
    int s = firstOfHome(h);
    int pos = h;
    while (i < M && t[pos].id != -1) {
        pos = (pos + 1) % M;
        i++;
    }
    if (i == M) {
        cout << "Full\n";
        return;
    }
    t[pos].id = id;
    t[pos].name = name;
    if (s != -1 && s != pos) {
        while (t[s].chain != -1) {
            s = t[s].chain;
        }
        t[s].chain = pos;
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
    for (int s = firstOfHome(id % M); s != -1; s = t[s].chain) {
        if (t[s].id == id) {
            cout << "Found " << t[s].name << " at " << s << endl;
            return 0;
        }
    }
    cout << "Not found\n";
}
