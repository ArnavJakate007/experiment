// Assignment 7, Problem 3: Heap sort with passes, comparisons and swaps
// Tested on random, sorted and reverse sorted numbers

#include <iostream>
using namespace std;

int comparisons, swaps;

void swapItems(int &x, int &y) {
    int t = x;
    x = y;
    y = t;
}

void display(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << " " << a[i];
    }
    cout << endl;
}

// Move a[i] down until both children are smaller (heap size is n)
void heapifyDown(int a[], int n, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n) {
            comparisons++;
            if (a[left] > a[largest]) {
                largest = left;
            }
        }
        if (right < n) {
            comparisons++;
            if (a[right] > a[largest]) {
                largest = right;
            }
        }
        if (largest == i) {
            return;
        }
        swapItems(a[i], a[largest]);
        swaps++;
        i = largest;
    }
}

void heapSort(int a[], int n) {
    comparisons = 0;
    swaps = 0;

    // Step 1: build a max heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(a, n, i);
    }
    cout << "Max heap:";
    display(a, n);

    // Step 2: move the max (root) to the end, then fix the smaller heap
    int pass = 1;
    for (int end = n - 1; end > 0; end--) {
        swapItems(a[0], a[end]);
        swaps++;
        heapifyDown(a, end, 0);
        cout << "Pass " << pass << ":";
        display(a, n);
        pass++;
    }
    cout << "Comparisons " << comparisons << ", swaps " << swaps << endl;
}

int main() {
    int random[] = {12, 5, 19, 3, 8};
    int sorted[] = {1, 2, 3, 4, 5};
    int reverse[] = {5, 4, 3, 2, 1};
    cout << "--Random--\n";
    heapSort(random, 5);
    cout << "--Sorted--\n";
    heapSort(sorted, 5);
    cout << "--Reverse--\n";
    heapSort(reverse, 5);
    return 0;
}
