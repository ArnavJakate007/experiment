// Assignment 7, Problem 4: Conference event scheduler (max heap by priority)
// Maximum 100 events. Heap is fixed after every change.

#include <iostream>
#include <string>
using namespace std;

struct Event {
    int id;
    string name;
    int priority, duration;
};

Event heap[100];
int n = 0;

void swapItems(Event &x, Event &y) {
    Event t = x;
    x = y;
    y = t;
}

// Returns the final index of the element
int heapifyUp(int i) {
    while (i > 0 && heap[(i - 1) / 2].priority < heap[i].priority) {
        swapItems(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    return i;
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

// Linear search by event ID; returns index or -1
int search(int id) {
    for (int i = 0; i < n; i++) {
        if (heap[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    int ch, id, priority;
    cout << "MENU: 1.Add(id name priority duration) 2.Execute 3.Modify(id "
            "priority) 4.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            Event e;
            cin >> e.id >> e.name >> e.priority >> e.duration;
            if (n == 100 || search(e.id) != -1) {
                cout << "Rejected\n";
            } else {
                heap[n] = e;
                heapifyUp(n);
                n++;
            }
        } else if (ch == 2) {
            if (n == 0) {
                cout << "No events\n";
                continue;
            }
            cout << "Executing " << heap[0].name << " (" << heap[0].duration
                 << " min)\n";
            n--;
            heap[0] = heap[n];
            heapifyDown(0);
        } else if (ch == 3) {
            cin >> id >> priority;
            int i = search(id);
            if (i == -1) {
                cout << "Not found\n";
            } else {
                // New priority may need moving up or down
                heap[i].priority = priority;
                i = heapifyUp(i);
                heapifyDown(i);
            }
        } else if (ch == 4) {
            for (int i = 0; i < n; i++) {
                cout << heap[i].id << " " << heap[i].name << " p=" << heap[i].priority
                     << endl;
            }
        }
    }
    return 0;
}
