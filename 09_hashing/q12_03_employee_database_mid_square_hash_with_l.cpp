// Problem 12.3: Employee database: mid-square hash with linear probing
// Difficulty: Medium

#include <iostream>
#include <string>
using namespace std;
const int M = 10;

struct E {
    long long id = -1;
    string name;
};

// Mid-square hash
int h(long long k) {
    return (k * k / 100) % M;
}

int main() {
    E t[M];
    int n;
    cin >> n;
    while (n--) {
        E e;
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
