// Problem 12.5: Smart placement portal (hashing with rehashing)
// Difficulty: Hard

#include <iostream>
#include <string>
using namespace std;

struct Record {
    int roll = 0;
    string name, company;
    float package = 0;
};

int sizes[] = {5, 11, 23, 47, 97};
int level = 0, total = 0;
Record table[97];

// Double hashing
int findSlot(int roll) {
    int size = sizes[level];
    int slot = roll % size;
    int step = 1 + roll % (size - 1);
    while (table[slot].roll != 0 && table[slot].roll != roll) {
        slot = (slot + step) % size;
    }
    return slot;
}

// Move all records into a bigger table
void resize() {
    Record old[97];
    int oldSize = sizes[level];
    for (int i = 0; i < oldSize; i++) {
        old[i] = table[i];
        table[i] = Record();
    }
    level++;
    for (int i = 0; i < oldSize; i++) {
        if (old[i].roll != 0) {
            table[findSlot(old[i].roll)] = old[i];
        }
    }
    cout << "Resized to " << sizes[level] << endl;
}

// Resize before the table passes 60% full
void add(Record r) {
    if (table[findSlot(r.roll)].roll == 0) {
        if (total + 1 > 0.6 * sizes[level]) {
            if (level == 4) {
                cout << "Portal full\n";
                return;
            }
            resize();
        }
        total++;
    }
    table[findSlot(r.roll)] = r;
}

void search(int roll) {
    Record r = table[findSlot(roll)];
    if (r.roll == roll) {
        cout << r.name << " placed at " << r.company << ", " << r.package
             << " LPA\n";
    } else {
        cout << "Not found\n";
    }
}

int main() {
    int ch, roll;
    cout << "MENU: 1.Add(roll name company package) 2.Search(roll) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            Record r;
            cin >> r.roll >> r.name >> r.company >> r.package;
            if (r.roll > 0) {
                add(r);
            }
        } else {
            cin >> roll;
            if (roll > 0) {
                search(roll);
            }
        }
    }
}
