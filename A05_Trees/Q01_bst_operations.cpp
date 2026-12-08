// Assignment 5, Problem 1: BST - create, insert, delete, level-wise display

#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
};

// Smaller keys go left, larger go right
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

// Three cases: leaf, one child, two children
Node *del(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }
    if (key < root->key) {
        root->left = del(root->left, key);
    } else if (key > root->key) {
        root->right = del(root->right, key);
    } else {
        // No left child: replace with right child
        if (root->left == NULL) {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        // No right child: replace with left child
        if (root->right == NULL) {
            Node *temp = root->left;
            delete root;
            return temp;
        }
        // Two children: copy smallest key of right subtree, then delete it
        Node *succ = root->right;
        while (succ->left != NULL) {
            succ = succ->left;
        }
        root->key = succ->key;
        root->right = del(root->right, succ->key);
    }
    return root;
}

// Level-wise display using an array queue, one level per line
void levelDisplay(Node *root) {
    if (root == NULL) {
        cout << "Empty\n";
        return;
    }
    Node *q[100];
    int front = 0, rear = 0;
    q[rear++] = root;
    while (front < rear) {
        int levelEnd = rear; // nodes before this index are on this level
        while (front < levelEnd) {
            Node *p = q[front++];
            cout << p->key << " ";
            if (p->left != NULL) {
                q[rear++] = p->left;
            }
            if (p->right != NULL) {
                q[rear++] = p->right;
            }
        }
        cout << endl;
    }
}

int main() {
    Node *root = NULL;
    int ch, key;
    cout << "MENU: 1.Insert(key) 2.Delete(key) 3.LevelDisplay 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> key;
            root = insert(root, key);
        } else if (ch == 2) {
            cin >> key;
            root = del(root, key);
            cout << "After deleting " << key << ":\n";
            levelDisplay(root);
        } else {
            levelDisplay(root);
        }
    }
    return 0;
}
