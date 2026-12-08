// Problem 7.4: Conference event scheduler (heap)
// Difficulty: Medium

#include <iostream>
#include <string>
using namespace std;

struct E {
    int id;
    string name;
    int pr, dur;
};

E h[100];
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

// Linear search by event ID
int find(int id) {
    for (int i = 0; i < n; i++) {
        if (h[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    int ch, id, pr;
    cout << "MENU: 1.Add(id name priority duration) 2.Execute 3.Modify(id "
            "priority) 4.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            E e;
            cin >> e.id >> e.name >> e.pr >> e.dur;
            if (n == 100 || find(e.id) >= 0) {
                cout << "Rejected\n";
            } else {
                h[n] = e;
                up(n++);
            }
        } else if (ch == 2) {
            if (!n) {
                cout << "No events\n";
                continue;
            }
            cout << "Executing " << h[0].name << " (" << h[0].dur << " min)\n";
            h[0] = h[--n];
            down(0);
        } else if (ch == 3) {
            cin >> id >> pr;
            int i = find(id);
            if (i < 0) {
                cout << "Not found\n";
            } else {
                h[i].pr = pr;
                up(i);
                down(find(id));
            }
        } else if (ch == 4) {
            for (int i = 0; i < n; i++) {
                cout << h[i].id << " " << h[i].name << " p=" << h[i].pr << endl;
            }
        }
    }
}
