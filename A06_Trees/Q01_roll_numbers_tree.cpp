// Assignment 6, Problem 1: Assign roll numbers by result using a tree
// Topper gets roll no. 1

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    float marks;
    Node *left, *right;
};

// BST by marks: higher marks go right
Node *insert(Node *root, string name, float marks) {
    if (root == NULL) {
        Node *n = new Node;
        n->name = name;
        n->marks = marks;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (marks > root->marks) {
        root->right = insert(root->right, name, marks);
    } else {
        root->left = insert(root->left, name, marks);
    }
    return root;
}

int roll = 1;

// Reverse inorder (right, root, left) visits highest marks first
void assignRoll(Node *root) {
    if (root == NULL) {
        return;
    }
    assignRoll(root->right);
    cout << roll << " " << root->name << " " << root->marks << endl;
    roll++;
    assignRoll(root->left);
}

int main() {
    int n;
    string name;
    float marks;
    Node *root = NULL;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> name >> marks;
        root = insert(root, name, marks);
    }
    assignRoll(root);
    return 0;
}
