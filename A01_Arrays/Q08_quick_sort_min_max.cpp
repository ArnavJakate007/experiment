// Assignment 1, Problem 8: Quick sort pass by pass, min and max by divide and conquer

#include <iostream>
using namespace std;
int a[100], n, passNo = 0;

// Exchange two numbers
void swapNum(int &x, int &y) {
    int t = x;
    x = y;
    y = t;
}

void printArray() {
    for (int i = 0; i < n; i++) {
        cout << " " << a[i];
    }
    cout << endl;
}

// Last element is the pivot; print after each pass
void quickSort(int low, int high) {
    if (low >= high) {
        return;
    }
    int pivot = a[high];
    int i = low;
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            swapNum(a[i], a[j]);
            i++;
        }
    }
    swapNum(a[i], a[high]);
    passNo++;
    cout << "Pass " << passNo << " (pivot " << pivot << "):";
    printArray();
    quickSort(low, i - 1);
    quickSort(i + 1, high);
}

// Solve both halves, then compare
void findMinMax(int low, int high, int &smallest, int &largest) {
    if (low == high) {
        smallest = a[low];
        largest = a[low];
        return;
    }
    int mid = (low + high) / 2;
    int min1, max1, min2, max2;
    findMinMax(low, mid, min1, max1);
    findMinMax(mid + 1, high, min2, max2);
    if (min1 < min2) {
        smallest = min1;
    } else {
        smallest = min2;
    }
    if (max1 > max2) {
        largest = max1;
    } else {
        largest = max2;
    }
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int smallest, largest;
    findMinMax(0, n - 1, smallest, largest);
    quickSort(0, n - 1);
    cout << "Min " << smallest << "  Max " << largest << endl;
}
