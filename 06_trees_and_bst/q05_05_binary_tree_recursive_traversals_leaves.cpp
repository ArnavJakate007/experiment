// Problem 5.5: Binary tree: recursive traversals, leaves, mirror
// Difficulty: Easy

#include <iostream>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

// Read in preorder; -1 means empty
Node *build() {
    int x;
    if (!(cin >> x) || x == -1) {
        return 0;
    }
    Node *t = new Node{x, 0, 0};
    t->left = build();
    t->right = build();
    return t;
}

void in(Node *t) {
    if (t) {
        in(t->left);
        cout << t->k << " ";
        in(t->right);
    }
}

void pre(Node *t) {
    if (t) {
        cout << t->k << " ";
        pre(t->left);
        pre(t->right);
    }
}

int leaves(Node *t) {
    if (!t) {
        return 0;
    }
    if (!t->left && !t->right) {
        return 1;
    }
    return leaves(t->left) + leaves(t->right);
}

void mirror(Node *t) {
    if (t) {
        swap(t->left, t->right);
        mirror(t->left);
        mirror(t->right);
    }
}

int main() {
    Node *root = build();
    cout << "Inorder: ";
    in(root);
    cout << "\nPreorder: ";
    pre(root);
    cout << "\nLeaves: " << leaves(root);
    mirror(root);
    cout << "\nMirror preorder: ";
    pre(root);
    cout << endl;
}
