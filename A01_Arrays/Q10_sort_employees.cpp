// Assignment 1, Problem 10: Sort employees by average of height and weight (Merge and Selection)

#include <iostream>
#include <string>
using namespace std;

struct Employee {
    string name;
    float height, weight, average;
};

int mergeCount = 0, selectionCount = 0;

// Split, sort both halves, merge
void mergeSort(Employee a[], int low, int high) {
    if (low >= high) {
        return;
    }
    int mid = (low + high) / 2;
    mergeSort(a, low, mid);
    mergeSort(a, mid + 1, high);
    Employee temp[100];
    int i = low, j = mid + 1, k = 0;
    while (i <= mid && j <= high) {
        mergeCount++;
        if (a[i].average <= a[j].average) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = a[i++];
    }
    while (j <= high) {
        temp[k++] = a[j++];
    }
    for (i = 0; i < k; i++) {
        a[low + i] = temp[i];
    }
}

// Bring the smallest remaining to the front
void selectionSort(Employee a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < n; j++) {
            selectionCount++;
            if (a[j].average < a[smallest].average) {
                smallest = j;
            }
        }
        Employee t = a[i];
        a[i] = a[smallest];
        a[smallest] = t;
    }
}

int main() {
    Employee a[100], b[100];
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i].name >> a[i].height >> a[i].weight;
        a[i].average = (a[i].height + a[i].weight) / 2;
        b[i] = a[i];
    }
    mergeSort(a, 0, n - 1);
    selectionSort(b, n);
    for (int i = 0; i < n; i++) {
        cout << a[i].name << " avg=" << a[i].average << endl;
    }
    cout << "Merge comparisons: " << mergeCount << endl;
    cout << "Selection comparisons: " << selectionCount << endl;

    // Conclusion
    cout << "Merge sort time: O(n log n), Selection sort time: O(n^2)\n";
    if (mergeCount <= selectionCount) {
        cout << "Conclusion: Merge sort takes less time\n";
    } else {
        cout << "Conclusion: Selection sort took less time for this small input\n";
    }
}
