// Assignment 11, Problem 4: Store and retrieve student records by roll number
// Hash function: roll % 11, collisions handled by chaining (linked list)

#include <iostream>
#include <string>
using namespace std;

const int SIZE = 11;

struct Student {
    int roll;
    string name;
    float marks;
    Student *next;
};

Student *table[SIZE];

// Search the chain for this roll number
Student *find(int roll) {
    for (Student *p = table[roll % SIZE]; p != NULL; p = p->next) {
        if (p->roll == roll) {
            return p;
        }
    }
    return NULL;
}

// New record goes at the front of its chain; an existing roll is updated
void store(int roll, string name, float marks) {
    Student *p = find(roll);
    if (p != NULL) {
        p->name = name;
        p->marks = marks;
        return;
    }
    int slot = roll % SIZE;
    Student *s = new Student;
    s->roll = roll;
    s->name = name;
    s->marks = marks;
    s->next = table[slot];
    table[slot] = s;
}

int main() {
    int ch, roll;
    for (int i = 0; i < SIZE; i++) {
        table[i] = NULL;
    }
    cout << "MENU: 1.Store(roll name marks) 2.Retrieve(roll) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        cin >> roll;
        if (roll < 0) {
            continue;
        }
        if (ch == 1) {
            string name;
            float marks;
            cin >> name >> marks;
            store(roll, name, marks);
        } else {
            Student *p = find(roll);
            if (p != NULL) {
                cout << p->roll << " " << p->name << " " << p->marks << endl;
            } else {
                cout << "Not found\n";
            }
        }
    }
    return 0;
}
