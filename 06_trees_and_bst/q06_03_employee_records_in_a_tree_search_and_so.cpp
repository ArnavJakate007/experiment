// Problem 6.3: Employee records in a tree: search and sort by ID
// Difficulty: Easy

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int id;
    string name;
    double sal;
    Node *left, *right;
};

// BST keyed by employee ID
void insert(Node *&t, int id, string s, double p) {
    if (!t) {
        t = new Node{id, s, p, 0, 0};
    } else if (id < t->id) {
        insert(t->left, id, s, p);
    } else if (id > t->id) {
        insert(t->right, id, s, p);
    } else {
        cout << "Duplicate ID\n";
    }
}

void show(Node *t) {
    if (t) {
        show(t->left);
        cout << t->id << " " << t->name << " " << t->sal << endl;
        show(t->right);
    }
}

int main() {
    int n, id;
    string s;
    double p;
    Node *root = NULL;
    cin >> n;
    while (n--) {
        cin >> id >> s >> p;
        insert(root, id, s, p);
    }
    cin >> id;
    Node *t = root;
    int steps = 0;
    while (t) {
        steps++;
        if (id == t->id) {
            break;
        }
        if (id < t->id) {
            t = t->left;
        } else {
            t = t->right;
        }
    }
    if (t) {
        cout << "Found " << t->name << " in " << steps << " comparisons\n";
    } else {
        cout << "Not found\n";
    }
    cout << "Sorted by ID:\n";
    show(root);
}
