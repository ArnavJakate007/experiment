// Problem 7.3: Heap sort with passes, comparisons and swaps
// Difficulty: Medium

#include <iostream>
using namespace std;
long cmpc, swp;

void show(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << " " << a[i];
    }
    cout << endl;
}

// Sift down, counting comparisons and swaps
void down(int a[], int n, int i) {
    while (true) {
        int b = i, l = 2 * i + 1, r = l + 1;
        if (l < n) {
            cmpc++;
            if (a[l] > a[b]) {
                b = l;
            }
        }
        if (r < n) {
            cmpc++;
            if (a[r] > a[b]) {
                b = r;
            }
        }
        if (b == i) {
            return;
        }
        swap(a[i], a[b]);
        swp++;
        i = b;
    }
}

// Build a max heap, then move the maximum to the end
void heapSort(int a[], int n) {
    cmpc = swp = 0;
    for (int i = n / 2 - 1; i >= 0; i--) {
        down(a, n, i);
    }
    cout << "Max heap:";
    show(a, n);
    for (int end = n - 1, p = 1; end > 0; end--, p++) {
        swap(a[0], a[end]);
        swp++;
        down(a, end, 0);
        cout << "Pass " << p << ":";
        show(a, n);
    }
    cout << "Comparisons " << cmpc << ", swaps " << swp << endl;
}

int main() {
    int r[] = {12, 5, 19, 3, 8}, s[] = {1, 2, 3, 4, 5}, v[] = {5, 4, 3, 2, 1};
    cout << "--Random--\n";
    heapSort(r, 5);
    cout << "--Sorted--\n";
    heapSort(s, 5);
    cout << "--Reverse--\n";
    heapSort(v, 5);
}
