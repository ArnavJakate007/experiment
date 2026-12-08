// Assignment 1, Problem 6: Search a student (S.Y., given division, name, roll no.)

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string year, div, name;
    int roll;
};

int main() {
    Student a[] = {{"TY", "A", "Ravi", 17},
             {"SY", "X", "Asha", 5},
             {"SY", "Y", "XYZ", 17},
             {"SY", "X", "XYZ", 17},
             {"BTech", "A", "Om", 3}};
    int n = 5, roll;
    string y = "SY", d, name;
    cin >> d >> name >> roll;

    // Linear search: all four fields must match
    for (int i = 0; i < n; i++) {
        cout << "Check index " << i << ": " << a[i].year << " " << a[i].div
             << " " << a[i].name << " " << a[i].roll << endl;
        if (a[i].year == y && a[i].div == d && a[i].roll == roll &&
            a[i].name == name) {
            cout << "Found at index " << i << endl;
            return 0;
        }
    }
    cout << "Not found\n";
}
