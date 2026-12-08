// Assignment 2, Problem 1: Vertex Club membership (singly linked list)

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int prn;
    string name;
    Node *next;
};

Node *divA = NULL;
Node *divB = NULL;

// Position 1 makes a new President
void insert(Node *&head, int pos, int prn, string name) {
    Node *node = new Node{prn, name, NULL};
    if (head == NULL || pos <= 1) {
        node->next = head;
        head = node;
        return;
    }
    Node *temp = head;
    for (int i = 1; i < pos - 1 && temp->next != NULL; i++) {
        temp = temp->next;
    }
    node->next = temp->next;
    temp->next = node;
}

// Skip over the node to delete it
void removeMember(Node *&head, int prn) {
    if (head == NULL) {
        cout << "Not found\n";
        return;
    }
    if (head->prn == prn) {
        head = head->next;
        return;
    }
    Node *temp = head;
    while (temp->next != NULL && temp->next->prn != prn) {
        temp = temp->next;
    }
    if (temp->next == NULL) {
        cout << "Not found\n";
        return;
    }
    temp->next = temp->next->next;
}

int countMembers(Node *head) {
    int total = 0;
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        total++;
    }
    return total;
}

void display(Node *head) {
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        cout << temp->prn << ":" << temp->name;
        if (temp == head) {
            cout << "(President)";
        } else if (temp->next == NULL) {
            cout << "(Secretary)";
        }
        cout << " ";
    }
    cout << endl;
}

void search(Node *head, int prn) {
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        if (temp->prn == prn) {
            cout << temp->name << endl;
            return;
        }
    }
    cout << "Not found\n";
}

// Compare every pair and swap the data
void sortByPRN(Node *head) {
    for (Node *i = head; i != NULL; i = i->next) {
        for (Node *j = i->next; j != NULL; j = j->next) {
            if (j->prn < i->prn) {
                int tempPrn = i->prn;
                i->prn = j->prn;
                j->prn = tempPrn;
                string tempName = i->name;
                i->name = j->name;
                j->name = tempName;
            }
        }
    }
}

// Turn each link backwards
void reverseList(Node *&head) {
    Node *previous = NULL;
    while (head != NULL) {
        Node *following = head->next;
        head->next = previous;
        previous = head;
        head = following;
    }
    head = previous;
}

// Join division B after division A
void concatenate() {
    if (divA == NULL) {
        divA = divB;
    } else {
        Node *temp = divA;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = divB;
    }
    divB = NULL;
}

int main() {
    int ch, prn, pos;
    string name;
    insert(divB, 1, 201, "Zara");
    insert(divB, 2, 202, "Yash");
    cout << "MENU: 1.Add(pos prn name) 2.Delete(prn) 3.Count 4.Display "
            "5.Search(prn) 6.Sort 7.Reverse 8.Concat 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> pos >> prn >> name;
            insert(divA, pos, prn, name);
        } else if (ch == 2) {
            cin >> prn;
            removeMember(divA, prn);
        } else if (ch == 3) {
            cout << "Count: " << countMembers(divA) << endl;
        } else if (ch == 4) {
            display(divA);
        } else if (ch == 5) {
            cin >> prn;
            search(divA, prn);
        } else if (ch == 6) {
            sortByPRN(divA);
        } else if (ch == 7) {
            reverseList(divA);
        } else if (ch == 8) {
            concatenate();
        }
    }
}
