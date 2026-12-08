// Assignment 7, Problem 1: Max heap using an array
// For index i: parent = (i - 1) / 2, left = 2i + 1, right = 2i + 2

#include <iostream>
using namespace std;

int heap[100];
int n = 0; // number of elements

void swapItems(int &x, int &y) {
    int t = x;
    x = y;
    y = t;
}

// Move the new element up while it is bigger than its parent
void heapifyUp(int i) {
    while (i > 0 && heap[(i - 1) / 2] < heap[i]) {
        swapItems(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Move the element down while a child is bigger
void heapifyDown(int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && heap[left] > heap[largest]) {
            largest = left;
        }
        if (right < n && heap[right] > heap[largest]) {
            largest = right;
        }
        if (largest == i) {
            return;
        }
        swapItems(heap[i], heap[largest]);
        i = largest;
    }
}

int main() {
    int ch, x;
    cout << "MENU: 1.Insert(x) 2.DeleteRoot 3.Display 4.Max 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> x;
            if (n == 100) {
                cout << "Full\n";
            } else {
                heap[n] = x;
                heapifyUp(n);
                n++;
            }
        } else if (ch == 2) {
            if (n == 0) {
                cout << "Empty\n";
            } else {
                // Put last element at root, then fix downwards
                cout << "Deleted " << heap[0] << endl;
                n--;
                heap[0] = heap[n];
                heapifyDown(0);
            }
        } else if (ch == 3) {
            cout << "Heap:";
            for (int i = 0; i < n; i++) {
                cout << " " << heap[i];
            }
            cout << endl;
        } else if (ch == 4) {
            if (n == 0) {
                cout << "Empty\n";
            } else {
                cout << "Max " << heap[0] << endl;
            }
        }
    }
    return 0;
}
