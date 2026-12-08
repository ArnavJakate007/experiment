// Assignment 1, Problem 9: Assign roll numbers by result (Bubble and Selection sort)

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    float marks;
};

void show(Student a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << " " << a[i].name << "(" << a[i].marks << ")";
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    Student a[100], b[100];
    for (int i = 0; i < n; i++) {
        cin >> a[i].name >> a[i].marks;
        b[i] = a[i];
    }
    cout << "Bubble sort\n";

    // Bubble sort, highest marks first
    for (int p = 0; p < n - 1; p++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - p; j++) {
            if (a[j].marks < a[j + 1].marks) {
                Student t = a[j];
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
            if (b[j].marks > b[mx].marks) {
                mx = j;
            }
        }
        Student t = b[i];
        b[i] = b[mx];
        b[mx] = t;
        cout << "Pass " << i + 1 << ":";
        show(b, n);
    }
    cout << "Roll numbers\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << " " << b[i].name << endl;
    }
}
