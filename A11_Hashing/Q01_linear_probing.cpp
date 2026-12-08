// Assignment 11, Problem 1: Hash table with linear probing
// Hash function: key % 10. On collision, try the next slot.

#include <iostream>
using namespace std;

const int SIZE = 10;
int table[SIZE]; // -1 means empty

int main() {
    int n, key;
    for (int i = 0; i < SIZE; i++) {
        table[i] = -1;
    }

    // Insert n keys
    cin >> n;
    for (int k = 0; k < n; k++) {
        cin >> key;
        int i = 0; // number of probes
        while (i < SIZE && table[(key + i) % SIZE] != -1) {
            i++;
        }
        if (i == SIZE) {
            cout << "Table full\n";
        } else {
            int slot = (key + i) % SIZE;
            table[slot] = key;
            cout << key << " -> slot " << slot << " after " << i << " probes\n";
        }
    }

    // Search: stop when the key or an empty slot is found
    cin >> key;
    for (int i = 0; i < SIZE; i++) {
        int slot = (key + i) % SIZE;
        if (table[slot] == -1) {
            break;
        }
        if (table[slot] == key) {
            cout << key << " found at " << slot << endl;
            return 0;
        }
    }
    cout << "Not found\n";
    return 0;
}
