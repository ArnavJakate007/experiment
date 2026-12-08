// Assignment 7, Problem 2: Hospital emergency patients (max heap by priority)

#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int id;
    string name;
    int priority; // 1 to 100, higher = more urgent
};

Patient heap[100];
int n = 0;

void swapItems(Patient &x, Patient &y) {
    Patient t = x;
    x = y;
    y = t;
}

void heapifyUp(int i) {
    while (i > 0 && heap[(i - 1) / 2].priority < heap[i].priority) {
        swapItems(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapifyDown(int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && heap[left].priority > heap[largest].priority) {
            largest = left;
        }
        if (right < n && heap[right].priority > heap[largest].priority) {
            largest = right;
        }
        if (largest == i) {
            return;
        }
        swapItems(heap[i], heap[largest]);
        i = largest;
    }
}

// Linear search by patient ID; returns index or -1
int search(int id) {
    for (int i = 0; i < n; i++) {
        if (heap[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    int ch;
    cout << "MENU: 1.Admit(id name priority) 2.Treat 3.Show 4.Search(id) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            Patient p;
            cin >> p.id >> p.name >> p.priority;
            if (n == 100 || p.priority < 1 || p.priority > 100 || search(p.id) != -1) {
                cout << "Rejected\n";
            } else {
                heap[n] = p;
                heapifyUp(n);
                n++;
            }
        } else if (ch == 2) {
            if (n == 0) {
                cout << "No patients\n";
                continue;
            }
            cout << "Treating " << heap[0].name << " (priority " << heap[0].priority
                 << ")\n";
            n--;
            heap[0] = heap[n];
            heapifyDown(0);
        } else if (ch == 3) {
            cout << "Waiting (heap order):\n";
            for (int i = 0; i < n; i++) {
                cout << heap[i].id << " " << heap[i].name << " " << heap[i].priority
                     << endl;
            }
        } else if (ch == 4) {
            int id;
            cin >> id;
            int i = search(id);
            if (i == -1) {
                cout << "Not found\n";
            } else {
                cout << heap[i].name << " priority " << heap[i].priority << endl;
            }
        }
    }
    return 0;
}
