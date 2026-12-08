// Problem 5.3: BST: search, minimum and maximum
// Difficulty: Easy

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
    }
    return root;
}

int main() {
    Node *root = NULL;
    int n, value, key;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> value;
        root = insert(root, value);
    }
    if (root == NULL) {
        cout << "Empty\n";
        return 0;
    }

    // Search for the key
    cin >> key;
    Node *temp = root;
    while (temp != NULL && temp->k != key) {
        cout << "Visit " << temp->k << endl;
        if (key < temp->k) {
            temp = temp->left;
        } else {
            temp = temp->right;
        }
    }
    if (temp != NULL) {
        cout << key << " found" << endl;
    } else {
        cout << key << " not found" << endl;
    }
    temp = root;
    while (temp->left != NULL) {
        temp = temp->left;
    }
    cout << "Min " << temp->k << endl;
    temp = root;
    while (temp->right != NULL) {
        temp = temp->right;
    }
    cout << "Max " << temp->k << endl;
}
