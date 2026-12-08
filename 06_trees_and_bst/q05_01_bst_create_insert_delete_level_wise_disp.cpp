// Problem 5.1: BST: create, insert, delete, level-wise display
// Difficulty: Medium

#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int k;
    Node *left, *right;
};

// Smaller keys go left, larger go right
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

// Leaf, one child, or two children (use inorder successor)
Node *del(Node *t, int k) {
    if (!t) {
        return 0;
    }
    if (k < t->k) {
        t->left = del(t->left, k);
    } else if (k > t->k) {
        t->right = del(t->right, k);
    } else {
        if (!t->left) {
            Node *c = t->right;
            delete t;
            return c;
        }
        if (!t->right) {
            Node *c = t->left;
            delete t;
            return c;
        }
        Node *s = t->right;
        while (s->left) {
            s = s->left;
        }
        t->k = s->k;
        t->right = del(t->right, s->k);
    }
    return t;
}

// Breadth-first: print one level per line
void levels(Node *t) {
    if (!t) {
        cout << "Empty\n";
        return;
    }
    queue<Node *> q;
    q.push(t);
    while (!q.empty()) {
        for (int n = q.size(); n > 0; n--) {
            Node *x = q.front();
            q.pop();
            cout << x->k << " ";
            if (x->left) {
                q.push(x->left);
            }
            if (x->right) {
                q.push(x->right);
            }
        }
        cout << endl;
    }
}

int main() {
    Node *root = NULL;
    int ch, k;
    cout << "MENU: 1.Insert(key) 2.Delete(key) 3.LevelDisplay 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            cin >> k;
            root = insert(root, k);
        } else if (ch == 2) {
            cin >> k;
            root = del(root, k);
            cout << "After deleting " << k << ":\n";
            levels(root);
        } else {
            levels(root);
        }
    }
}
