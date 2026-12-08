// Assignment 5, Problem 5: Binary tree - recursive inorder, preorder,
// leaf count and mirror image

#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
};

// Read the tree in preorder; -1 means no node
Node *build() {
    int x;
    if (!(cin >> x) || x == -1) {
        return NULL;
    }
    Node *n = new Node;
    n->key = x;
    n->left = build();
    n->right = build();
    return n;
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

void preorder(Node *root) {
    if (root != NULL) {
        cout << root->key << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

int countLeaves(Node *root) {
    if (root == NULL) {
        return 0;
    }
    if (root->left == NULL && root->right == NULL) {
        return 1;
    }
    return countLeaves(root->left) + countLeaves(root->right);
}

void mirror(Node *root) {
    if (root != NULL) {
        Node *temp = root->left;
        root->left = root->right;
        root->right = temp;
        mirror(root->left);
        mirror(root->right);
    }
}

int main() {
    Node *root = build();
    cout << "Inorder: ";
    inorder(root);
    cout << "\nPreorder: ";
    preorder(root);
    cout << "\nLeaves: " << countLeaves(root);
    mirror(root);
    cout << "\nMirror preorder: ";
    preorder(root);
    cout << endl;
    return 0;
}
