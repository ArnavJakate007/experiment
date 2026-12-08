// Assignment 12, Problem 3: Employee database: mid-square hash with linear probing

#include <iostream>
#include <string>
using namespace std;
const int M = 10;

struct Employee {
    long long id;
    string name;
};

// Mid-square hash
int h(long long k) {
    return (k * k / 100) % M;
}

int main() {
    Employee t[M];
    for (int i = 0; i < M; i++) {
        t[i].id = -1; // -1 means empty slot
    }
    int n;
    cin >> n;
    while (n--) {
        Employee e;
        cin >> e.id >> e.name;
        int home = h(e.id), i = 0;
        while (i < M && t[(home + i) % M].id != -1) {
            i++;
        }
        if (i == M) {
            cout << "Full\n";
            continue;
        }
        t[(home + i) % M] = e;
        cout << e.id << "^2=" << e.id * e.id << " home " << home << " placed "
             << (home + i) % M << endl;
    }
    long long key;
    cin >> key;
    for (int i = 0; i < M; i++) {
        int s = (h(key) + i) % M;
        if (t[s].id == -1) {
            break;
        }
        if (t[s].id == key) {
            cout << "Found " << t[s].name << " at " << s << endl;
            return 0;
        }
    }
    cout << "Not found\n";
}
