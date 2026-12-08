// Problem 6.2: BST of numbers: insert, delete, find, show
// Difficulty: Medium

#include <iostream>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

// Smaller goes left, bigger goes right
Node *insert(Node *root, int key) {
    if (root == NULL) {
        return new Node{key, NULL, NULL};
    }
    if (key < root->k) {
        root->left = insert(root->left, key);
    } else if (key > root->k) {
        root->right = insert(root->right, key);
    } else {
        cout << "Duplicate\n";
    }
    return root;
}

bool find(Node *root, int key) {
    if (root == NULL) {
        return false;
    }
    if (key == root->k) {
        return true;
    }
    if (key < root->k) {
        return find(root->left, key);
    }
    return find(root->right, key);
}

// Returns the new root of this subtree
Node *removeKey(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }
    if (key < root->k) {
        root->left = removeKey(root->left, key);
    } else if (key > root->k) {
        root->right = removeKey(root->right, key);
    } else {
        if (root->left == NULL) {
            return root->right;
        }
        if (root->right == NULL) {
            return root->left;
        }
        Node *next = root->right;
        while (next->left != NULL) {
            next = next->left;
        }
        root->k = next->k;
        root->right = removeKey(root->right, next->k);
    }
    return root;
}

void show(Node *root) {
    if (root == NULL) {
        return;
    }
    show(root->left);
    cout << root->k << " ";
    show(root->right);
}

int main() {
    Node *root = NULL;
    int ch, key;
    cout << "MENU: 1.Insert 2.Delete 3.Find 4.Show 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 4) {
            show(root);
            cout << endl;
            continue;
        }
        cin >> key;
        if (ch == 1) {
            root = insert(root, key);
        } else if (ch == 2) {
            if (find(root, key)) {
                root = removeKey(root, key);
            } else {
                cout << "Not found\n";
            }
        } else if (ch == 3) {
            if (find(root, key)) {
                cout << key << " found" << endl;
            } else {
                cout << key << " not found" << endl;
            }
        }
    }
}
