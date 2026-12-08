// Assignment 6, Problem 5: Product inventory - delete operations
// 1. Delete a product using its product code
// 2. Delete all expired products
// Tree is ordered by product name. Dates are YYYYMMDD numbers.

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

// Tree is ordered by name, not code, so search every node
Node *findCode(Node *p, string code) {
    if (p == NULL || p->code == code) {
        return p;
    }
    Node *found = findCode(p->left, code);
    if (found != NULL) {
        return found;
    }
    return findCode(p->right, code);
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

void display(Node *p) {
    if (p != NULL) {
        display(p->left);
        cout << p->name << " " << p->code << " " << p->price << " qty " << p->qty
             << " recv " << p->received << " exp " << p->expiry << endl;
        display(p->right);
    }
}

// Copy all product details from b into a (links are not copied)
void copyData(Node *a, Node *b) {
    a->code = b->code;
    a->name = b->name;
    a->price = b->price;
    a->qty = b->qty;
    a->received = b->received;
    a->expiry = b->expiry;
}

// Normal BST delete by name
Node *deleteName(Node *p, string name) {
    if (p == NULL) {
        return NULL;
    }
    if (name < p->name) {
        p->left = deleteName(p->left, name);
    } else if (name > p->name) {
        p->right = deleteName(p->right, name);
    } else {
        if (p->left == NULL) {
            Node *temp = p->right;
            delete p;
            return temp;
        }
        if (p->right == NULL) {
            Node *temp = p->left;
            delete p;
            return temp;
        }
        // Two children: use the smallest node of the right subtree
        Node *succ = p->right;
        while (succ->left != NULL) {
            succ = succ->left;
        }
        copyData(p, succ);
        p->right = deleteName(p->right, succ->name);
    }
    return p;
}

// Find the first expired product (preorder); NULL if none
Node *findExpired(Node *p, int today) {
    if (p == NULL) {
        return NULL;
    }
    if (p->expiry < today) {
        return p;
    }
    Node *found = findExpired(p->left, today);
    if (found != NULL) {
        return found;
    }
    return findExpired(p->right, today);
}

int main() {
    int ch, today;
    string code;
    cout << "MENU: 1.Insert(code name price qty recv exp) 2.Show "
            "4.DeleteCode(code) 5.DeleteExpired(today) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            Node *n = new Node;
            cin >> n->code >> n->name >> n->price >> n->qty >> n->received >> n->expiry;
            n->left = NULL;
            n->right = NULL;
            if (findCode(root, n->code) != NULL) {
                cout << "Duplicate code\n";
            } else {
                root = insert(root, n);
            }
        } else if (ch == 2) {
            display(root);
        } else if (ch == 4) {
            cin >> code;
            Node *p = findCode(root, code);
            if (p == NULL) {
                cout << "Code not found\n";
            } else {
                string name = p->name;
                root = deleteName(root, name);
                cout << "Deleted " << name << endl;
            }
        } else if (ch == 5) {
            // Keep deleting until no expired product is left
            cin >> today;
            Node *p = findExpired(root, today);
            while (p != NULL) {
                string name = p->name;
                root = deleteName(root, name);
                cout << "Removed expired " << name << endl;
                p = findExpired(root, today);
            }
        }
    }
    return 0;
}
