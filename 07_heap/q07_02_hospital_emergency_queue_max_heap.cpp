// Problem 7.2: Hospital emergency queue (max heap)
// Difficulty: Medium

#include <iostream>
#include <string>
using namespace std;

struct P {
    int id;
    string name;
    int pr;
};

P h[100];
int n = 0;

// Sift up by priority
void up(int i) {
    while (i && h[(i - 1) / 2].pr < h[i].pr) {
        swap(h[i], h[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Sift down by priority
void down(int i) {
    while (true) {
        int b = i, l = 2 * i + 1, r = l + 1;
        if (l < n && h[l].pr > h[b].pr) {
            b = l;
        }
        if (r < n && h[r].pr > h[b].pr) {
            b = r;
        }
        if (b == i) {
            return;
        }
        swap(h[i], h[b]);
        i = b;
    }
}

// Linear search by patient ID
int find(int id) {
    for (int i = 0; i < n; i++) {
        if (h[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    int ch;
    cout << "MENU: 1.Admit(id name priority) 2.Treat 3.Show 4.Search(id) "
            "0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            P p;
            cin >> p.id >> p.name >> p.pr;
            if (n == 100 || p.pr < 1 || p.pr > 100 || find(p.id) >= 0) {
                cout << "Rejected\n";
            } else {
                h[n] = p;
                up(n++);
            }
        } else if (ch == 2) {
            if (!n) {
                cout << "No patients\n";
                continue;
            }
            cout << "Treating " << h[0].name << " (priority " << h[0].pr
                 << ")\n";
            h[0] = h[--n];
            down(0);
        } else if (ch == 3) {
            cout << "Waiting (heap order):\n";
            for (int i = 0; i < n; i++) {
                cout << h[i].id << " " << h[i].name << " " << h[i].pr << endl;
            }
        } else if (ch == 4) {
            int id;
            cin >> id;
            int i = find(id);
            if (i < 0) {
                cout << "Not found\n";
            } else {
                cout << h[i].name << " priority " << h[i].pr << endl;
            }
        }
    }
}
