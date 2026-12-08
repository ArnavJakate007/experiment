// Assignment 2, Problem 3: Appointment scheduler (linked list)

#include <iostream>
using namespace std;

struct Node {
    int start, end;
    Node *next;
};

Node *head = NULL;

// Check limits and overlap, then add at the front
void book(int start, int end) {
    if (start < 540 || end > 1020 || end - start < 30 || end - start > 120) {
        cout << "Invalid time or duration\n";
        return;
    }
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        if (start < temp->end && end > temp->start) {
            cout << "Slot overlaps\n";
            return;
        }
    }
    Node *node = new Node{start, end, head};
    head = node;
    cout << "Booked " << start << "-" << end << endl;
}

// Needs an exact start and end match
void cancel(int start, int end) {
    Node *previous = NULL;
    Node *temp = head;
    while (temp != NULL && (temp->start != start || temp->end != end)) {
        previous = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        cout << "No such appointment\n";
        return;
    }
    if (previous == NULL) {
        head = temp->next;
    } else {
        previous->next = temp->next;
    }
    delete temp;
    cout << "Cancelled\n";
}

// (d) Swap the data
void sortData() {
    for (Node *i = head; i != NULL; i = i->next) {
        for (Node *j = i->next; j != NULL; j = j->next) {
            if (j->start < i->start) {
                int t = i->start;
                i->start = j->start;
                j->start = t;
                t = i->end;
                i->end = j->end;
                j->end = t;
            }
        }
    }
}

// (e) Move whole nodes into a sorted list
void sortPointers() {
    Node *sorted = NULL;
    while (head != NULL) {
        Node *node = head;
        head = head->next;
        if (sorted == NULL || node->start < sorted->start) {
            node->next = sorted;
            sorted = node;
        } else {
            Node *temp = sorted;
            while (temp->next != NULL && temp->next->start < node->start) {
                temp = temp->next;
            }
            node->next = temp->next;
            temp->next = node;
        }
    }
    head = sorted;
}

// Free time is the gap between appointments
void showFree() {
    sortPointers();
    int freeFrom = 540;
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        if (temp->start - freeFrom >= 30) {
            cout << "Free " << freeFrom << "-" << temp->start << endl;
        }
        freeFrom = temp->end;
    }
    if (1020 - freeFrom >= 30) {
        cout << "Free " << freeFrom << "-1020" << endl;
    }
}

void show() {
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        cout << "[" << temp->start << "-" << temp->end << "] ";
    }
    cout << endl;
}

int main() {
    int ch, start, end;
    cout << "MENU: 1.Free 2.Book(start end) 3.Cancel(start end) 4.Show "
            "5.DataSort 6.PointerSort 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            showFree();
        } else if (ch == 2) {
            cin >> start >> end;
            book(start, end);
        } else if (ch == 3) {
            cin >> start >> end;
            cancel(start, end);
        } else if (ch == 4) {
            show();
        } else if (ch == 5) {
            sortData();
        } else if (ch == 6) {
            sortPointers();
        }
    }
}
