// Assignment 1, Problem 7: Bubble sort and Quick sort on student records, count swaps

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int roll;
    float marks;
};

int bubbleSwaps = 0, quickSwaps = 0;

// Exchange two records
void swapStudent(Student &x, Student &y) {
    Student t = x;
    x = y;
    y = t;
}

// Swap neighbours that are in the wrong order
void bubbleSort(Student a[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            if (a[j].roll > a[j + 1].roll) {
                swapStudent(a[j], a[j + 1]);
                bubbleSwaps++;
            }
        }
    }
}

// Last element is the pivot
void quickSort(Student a[], int low, int high) {
    if (low >= high) {
        return;
    }
    int pivot = a[high].roll;
    int i = low;
    for (int j = low; j < high; j++) {
        if (a[j].roll < pivot) {
            if (i != j) {
                swapStudent(a[i], a[j]);
                quickSwaps++;
            }
            i++;
        }
    }
    if (i != high) {
        swapStudent(a[i], a[high]);
        quickSwaps++;
    }
    quickSort(a, low, i - 1);
    quickSort(a, i + 1, high);
}

int main() {
    Student a[100], b[100];
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i].name >> a[i].roll >> a[i].marks;
        b[i] = a[i];
    }
    bubbleSort(a, n);
    quickSort(b, 0, n - 1);
    for (int i = 0; i < n; i++) {
        cout << a[i].roll << " " << a[i].name << " " << a[i].marks << endl;
    }
    cout << "Bubble swaps: " << bubbleSwaps << endl;
    cout << "Quick swaps: " << quickSwaps << endl;
}
