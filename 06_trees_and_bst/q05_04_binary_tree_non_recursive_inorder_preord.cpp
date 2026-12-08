// Problem 5.4: Binary tree: non-recursive inorder, preorder, leaves, mirror
// Difficulty: Medium

#include <iostream>
#include <stack>
#include <queue>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

// Build level by level; -1 means no child
Node *build() {
    int x;
    if (!(cin >> x) || x == -1) {
        return 0;
    }
    Node *root = new Node{x, 0, 0};
    queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
        Node *p = q.front();
        q.pop();
        if (cin >> x && x != -1) {
            p->left = new Node{x, 0, 0};
            q.push(p->left);
        }
        if (cin >> x && x != -1) {
            p->right = new Node{x, 0, 0};
            q.push(p->right);
        }
    }
    return root;
}

// Go left as far as possible, visit, then go right
void inorder(Node *t) {
    stack<Node *> s;
    while (t || !s.empty()) {
        while (t) {
            s.push(t);
            t = t->left;
        }
        t = s.top();
        s.pop();
        cout << t->k << " ";
        t = t->right;
    }
    cout << endl;
}

// Push right first so left is processed first
void preorder(Node *t) {
    stack<Node *> s;
    if (t) {
        s.push(t);
    }
    while (!s.empty()) {
        t = s.top();
        s.pop();
        cout << t->k << " ";
        if (t->right) {
            s.push(t->right);
        }
        if (t->left) {
            s.push(t->left);
        }
    }
    cout << endl;
}

// Count leaves; optionally swap children
int leavesAndMirror(Node *t, bool mirror) {
    int c = 0;
    stack<Node *> s;
    if (t) {
        s.push(t);
    }
    while (!s.empty()) {
        t = s.top();
        s.pop();
        if (!t->left && !t->right) {
            c++;
        }
        if (mirror) {
            swap(t->left, t->right);
        }
        if (t->left) {
            s.push(t->left);
        }
        if (t->right) {
            s.push(t->right);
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
}
