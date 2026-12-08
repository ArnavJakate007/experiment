// Problem 1.9: Assign roll numbers by result (Bubble and Selection sort)
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct S {
    string n;
    float m;
};

void show(S a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << " " << a[i].n << "(" << a[i].m << ")";
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    S a[100], b[100];
    for (int i = 0; i < n; i++) {
        cin >> a[i].n >> a[i].m;
        b[i] = a[i];
    }
    cout << "Bubble sort\n";

    // Bubble sort, highest marks first
    for (int p = 0; p < n - 1; p++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - p; j++) {
            if (a[j].m < a[j + 1].m) {
                S t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                swapped = true;
            }
        }
        cout << "Pass " << p + 1 << ":";
        show(a, n);
        if (!swapped) {
            break;
        }
    }
    cout << "Selection sort\n";

    // Selection sort: bring the highest remaining to position i
    for (int i = 0; i < n - 1; i++) {
        int mx = i;
        for (int j = i + 1; j < n; j++) {
            if (b[j].m > b[mx].m) {
                mx = j;
            }
        }
        S t = b[i];
        b[i] = b[mx];
        b[mx] = t;
        cout << "Pass " << i + 1 << ":";
        show(b, n);
    }
    cout << "Roll numbers\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << " " << b[i].n << endl;
    }
}
