// Assignment 5, Problem 4: Binary tree: non-recursive inorder, preorder, leaves, mirror

#include <iostream>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

Node *newNode(int x) {
    Node *n = new Node;
    n->k = x;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// Build level by level using an array queue; -1 means no child
Node *build() {
    int x;
    if (!(cin >> x) || x == -1) {
        return NULL;
    }
    Node *q[100];
    int front = 0, rear = 0;
    Node *root = newNode(x);
    q[rear++] = root;
    while (front < rear) {
        Node *p = q[front++];
        if (cin >> x && x != -1) {
            p->left = newNode(x);
            q[rear++] = p->left;
        }
        if (cin >> x && x != -1) {
            p->right = newNode(x);
            q[rear++] = p->right;
        }
    }
    return root;
}

// Go left as far as possible, visit, then go right
void inorder(Node *t) {
    Node *st[100];
    int top = -1;
    while (t != NULL || top >= 0) {
        while (t != NULL) {
            st[++top] = t;
            t = t->left;
        }
        t = st[top--];
        cout << t->k << " ";
        t = t->right;
    }
    cout << endl;
}

// Push right first so left is processed first
void preorder(Node *t) {
    Node *st[100];
    int top = -1;
    if (t != NULL) {
        st[++top] = t;
    }
    while (top >= 0) {
        t = st[top--];
        cout << t->k << " ";
        if (t->right) {
            st[++top] = t->right;
        }
        if (t->left) {
            st[++top] = t->left;
        }
    }
    cout << endl;
}

// Count leaves; if mirror is true also swap children
int leavesAndMirror(Node *t, bool mirror) {
    Node *st[100];
    int top = -1, c = 0;
    if (t != NULL) {
        st[++top] = t;
    }
    while (top >= 0) {
        t = st[top--];
        if (!t->left && !t->right) {
            c++;
        }
        if (mirror) {
            Node *temp = t->left;
            t->left = t->right;
            t->right = temp;
        }
        if (t->left) {
            st[++top] = t->left;
        }
        if (t->right) {
            st[++top] = t->right;
        }
    }
    return c;
}

int main() {
    Node *root = build();
    cout << "Inorder: ";
    inorder(root);
    cout << "Preorder: ";
    preorder(root);
    cout << "Leaves: " << leavesAndMirror(root, false) << endl;
    leavesAndMirror(root, true);
    cout << "Mirror inorder: ";
    inorder(root);
    return 0;
}
