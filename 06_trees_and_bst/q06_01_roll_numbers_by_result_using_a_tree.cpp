// Problem 6.1: Roll numbers by result using a tree
// Difficulty: Medium

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    float m;
    Node *left, *right;
};

// BST keyed by marks
void insert(Node *&t, string s, float m) {
    if (!t) {
        t = new Node{s, m, 0, 0};
    } else if (m > t->m) {
        insert(t->right, s, m);
    } else {
        insert(t->left, s, m);
    }
}

// Reverse inorder visits highest marks first
void assign(Node *t, int &roll) {
    if (!t) {
        return;
    }
    assign(t->right, roll);
    cout << roll++ << " " << t->name << " " << t->m << endl;
    assign(t->left, roll);
}

int main() {
    int n, roll = 1;
    string s;
    float m;
    Node *root = NULL;
    cin >> n;
    while (n--) {
        cin >> s >> m;
        insert(root, s, m);
    }
    assign(root, roll);
}
