// Problem 6.4 / 6.5: Product inventory: insert, show, expired list, delete
// Difficulty: Hard

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct P {
    string code, name;
    double price;
    int qty, recv, exp;
};

struct Node {
    P p;
    Node *left, *right;
};

// BST keyed by product name
void insert(Node *&t, const P &p) {
    if (!t) {
        t = new Node{p, 0, 0};
    } else if (p.name < t->p.name) {
        insert(t->left, p);
    } else if (p.name > t->p.name) {
        insert(t->right, p);
    } else {
        cout << "Duplicate name\n";
    }
}

void show(Node *t) {
    if (t) {
        show(t->left);
        cout << t->p.name << " " << t->p.code << " " << t->p.price << " qty "
             << t->p.qty << " recv " << t->p.recv << " exp " << t->p.exp
             << endl;
        show(t->right);
    }
}

// Preorder: node, left, right
void expired(Node *t, int today, vector<string> &v) {
    if (t) {
        if (t->p.exp < today) {
            v.push_back(t->p.name);
        }
        expired(t->left, today, v);
        expired(t->right, today, v);
    }
}

// Tree is not ordered by code, so search everywhere
Node *findCode(Node *t, const string &c) {
    if (!t || t->p.code == c) {
        return t;
    }
    Node *x = findCode(t->left, c);
    if (x) {
        return x;
    }
    return findCode(t->right, c);
}

// Standard BST delete by name
void del(Node *&t, const string &name) {
    if (!t) {
        return;
    }
    if (name < t->p.name) {
        del(t->left, name);
    } else if (name > t->p.name) {
        del(t->right, name);
    } else if (t->left && t->right) {
        Node *s = t->right;
        while (s->left) {
            s = s->left;
        }
        t->p = s->p;
        del(t->right, t->p.name);
    } else {
        Node *d = t;
        if (t->left) {
            t = t->left;
        } else {
            t = t->right;
        }
        delete d;
    }
}

int main() {
    Node *root = NULL;
    int ch, today;
    cout << "MENU: 1.Insert(code name price qty recv exp) 2.Show "
            "3.Expired(today) 4.DeleteCode(code) 5.DeleteExpired(today) "
            "0.Exit\n";
    while (cin >> ch && ch != 0) {
        if (ch == 1) {
            P p;
            cin >> p.code >> p.name >> p.price >> p.qty >> p.recv >> p.exp;
            if (findCode(root, p.code)) {
                cout << "Duplicate code\n";
            } else {
                insert(root, p);
            }
        } else if (ch == 2) {
            show(root);
        } else if (ch == 3) {
            cin >> today;
            vector<string> v;
            expired(root, today, v);
            cout << "Expired:";
            for (string s : v) {
                cout << " " << s;
            }
            cout << endl;
        } else if (ch == 4) {
            string c;
            cin >> c;
            Node *x = findCode(root, c);
            if (x) {
                string nm = x->p.name;
                del(root, nm);
                cout << "Deleted " << nm << endl;
            } else {
                cout << "Code not found\n";
            }
        } else if (ch == 5) {
            cin >> today;
            vector<string> v;
            expired(root, today, v);
            for (string s : v) {
                del(root, s);
                cout << "Removed expired " << s << endl;
            }
        }
    }
}
