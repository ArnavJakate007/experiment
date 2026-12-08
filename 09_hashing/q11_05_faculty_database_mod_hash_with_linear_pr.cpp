// Problem 11.5: Faculty database: MOD hash with linear probing
// Difficulty: Medium

#include <iostream>
#include <string>
using namespace std;
const int M = 10;

struct F {
    int id = -1;
    string name, dept;
};

int main() {
    F t[M];
    int n;
    cin >> n;

    // Insert with linear probing
    while (n--) {
        F f;
        cin >> f.id >> f.name >> f.dept;
        int i = 0;
        while (i < M && t[(f.id + i) % M].id != -1) {
            i++;
        }
        if (i == M) {
            cout << "Full\n";
        } else {
            t[(f.id + i) % M] = f;
        }
    }
    for (int i = 0; i < M; i++) {
        if (t[i].id != -1) {
            cout << i << ": " << t[i].id << " " << t[i].name << " " << t[i].dept
                 << endl;
        }
    }
    int key;

    // Search from the home slot and count probes
    cin >> key;
    for (int i = 0; i < M; i++) {
        int s = (key + i) % M;
        if (t[s].id == -1) {
            break;
        }
        if (t[s].id == key) {
            cout << "Found " << t[s].name << " at " << s << " with " << i + 1
                 << " probes\n";
            return 0;
        }
    }
    cout << "Not found\n";
}
