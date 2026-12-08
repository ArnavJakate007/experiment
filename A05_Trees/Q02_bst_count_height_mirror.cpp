// Assignment 5, Problem 2: BST - count nodes, height, mirror image

#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
};

Node *insert(Node *root, int key) {
    if (root == NULL) {
        Node *n = new Node;
        n->key = key;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    return root;
}

// Nodes = 1 + nodes in left + nodes in right
int countNodes(Node *root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Height = number of levels
int height(Node *root) {
    if (root == NULL) {
        return 0;
    }
    int lh = height(root->left);
    int rh = height(root->right);
    if (lh > rh) {
        return 1 + lh;
    }
    return 1 + rh;
}

// Swap left and right at every node
void mirror(Node *root) {
    if (root == NULL) {
        return;
    }
    Node *temp = root->left;
    root->left = root->right;
    root->right = temp;
    mirror(root->left);
    mirror(root->right);
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

int main() {
    int n, key;
    Node *root = NULL;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> key;
        root = insert(root, key);
    }
    cout << "Nodes: " << countNodes(root) << endl;
    cout << "Height: " << height(root) << endl;
    cout << "Inorder: ";
    inorder(root);
    mirror(root);
    cout << "\nMirror inorder: ";
    inorder(root);
    cout << endl;
    return 0;
}
