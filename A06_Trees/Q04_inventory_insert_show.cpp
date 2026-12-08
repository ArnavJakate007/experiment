// Assignment 6, Problem 4: Product inventory using a search tree
// 1. Insert (tree ordered by product name)
// 2. Display all items (inorder)
// 3. List expired items (preorder)
// Dates are written as YYYYMMDD numbers, e.g. 20261207

#include <iostream>
#include <string>
using namespace std;

struct Node {
    string code, name;
    double price;
    int qty, received, expiry;
    Node *left, *right;
};

Node *root = NULL;

// Is this product code already used? (search the whole tree)
bool codeExists(Node *p, string code) {
    if (p == NULL) {
        return false;
    }
    if (p->code == code) {
        return true;
    }
    return codeExists(p->left, code) || codeExists(p->right, code);
}

// BST by product name
Node *insert(Node *p, Node *n) {
    if (p == NULL) {
        return n;
    }
    if (n->name < p->name) {
        p->left = insert(p->left, n);
    } else if (n->name > p->name) {
        p->right = insert(p->right, n);
    } else {
        cout << "Duplicate name\n";
    }
    return p;
}

// Inorder: names in alphabetical order
void display(Node *p) {
    if (p != NULL) {
        display(p->left);
        cout << p->name << " " << p->code << " " << p->price << " qty " << p->qty
             << " recv " << p->received << " exp " << p->expiry << endl;
        display(p->right);
    }
}

// Preorder: node, left, right
void listExpired(Node *p, int today) {
    if (p != NULL) {
        if (p->expiry < today) {
            cout << " " << p->name;
        }
        listExpired(p->left, today);
        listExpired(p->right, today);
    }
}

int main() {
    int ch, today;
    cout << "MENU: 1.Insert(code name price qty recv exp) 2.Show "
            "3.Expired(today) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            Node *n = new Node;
            cin >> n->code >> n->name >> n->price >> n->qty >> n->received >> n->expiry;
            n->left = NULL;
            n->right = NULL;
            if (codeExists(root, n->code)) {
                cout << "Duplicate code\n";
            } else {
                root = insert(root, n);
            }
        } else if (ch == 2) {
            display(root);
        } else if (ch == 3) {
            cin >> today;
            cout << "Expired:";
            listExpired(root, today);
            cout << endl;
        }
    }
    return 0;
}
