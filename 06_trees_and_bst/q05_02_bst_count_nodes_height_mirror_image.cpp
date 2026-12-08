// Problem 5.2: BST: count nodes, height, mirror image
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

Node *insert(Node *t, int k) {
    if (!t) {
        return new Node{k, 0, 0};
    }
    if (k < t->k) {
        t->left = insert(t->left, k);
    } else if (k > t->k) {
        t->right = insert(t->right, k);
    }
    return t;
}

// Nodes = 1 + left subtree + right subtree
int count(Node *t) {
    if (!t) {
        return 0;
    }
    return 1 + count(t->left) + count(t->right);
}

// Height counted as number of levels
int height(Node *t) {
    if (!t) {
        return 0;
    }
    int a = height(t->left), b = height(t->right);
    return 1 + max(a, b);
}

// Swap children at every node
void mirror(Node *t) {
    if (!t) {
        return;
    }
    swap(t->left, t->right);
    mirror(t->left);
    mirror(t->right);
}

void inorder(Node *t) {
    if (t) {
        inorder(t->left);
        cout << t->k << " ";
        inorder(t->right);
    }
}

int main() {
    int n, k;
    Node *root = NULL;
    cin >> n;
    while (n--) {
        cin >> k;
        root = insert(root, k);
    }
    cout << "Nodes: " << count(root) << "\nHeight: " << height(root)
         << "\nInorder: ";
    inorder(root);
    mirror(root);
    cout << "\nMirror inorder: ";
    inorder(root);
    cout << endl;
}
