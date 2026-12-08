// Assignment 6, Problem 3: Search an employee record using a tree
// and display records sorted by employee ID

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int id;
    string name;
    double salary;
    Node *left, *right;
};

// BST by employee ID
Node *insert(Node *root, int id, string name, double salary) {
    if (root == NULL) {
        Node *n = new Node;
        n->id = id;
        n->name = name;
        n->salary = salary;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (id < root->id) {
        root->left = insert(root->left, id, name, salary);
    } else if (id > root->id) {
        root->right = insert(root->right, id, name, salary);
    } else {
        cout << "Duplicate ID\n";
    }
    return root;
}

// Inorder traversal gives IDs in ascending order
void showSorted(Node *root) {
    if (root != NULL) {
        showSorted(root->left);
        cout << root->id << " " << root->name << " " << root->salary << endl;
        showSorted(root->right);
    }
}

int main() {
    int n, id;
    string name;
    double salary;
    Node *root = NULL;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> id >> name >> salary;
        root = insert(root, id, name, salary);
    }

    // Search: go left or right, counting comparisons
    cin >> id;
    Node *p = root;
    int steps = 0;
    while (p != NULL) {
        steps++;
        if (id == p->id) {
            break;
        }
        if (id < p->id) {
            p = p->left;
        } else {
            p = p->right;
        }
    }
    if (p != NULL) {
        cout << "Found " << p->name << " in " << steps << " comparisons\n";
    } else {
        cout << "Not found\n";
    }
    cout << "Sorted by ID:\n";
    showSorted(root);
    return 0;
}
