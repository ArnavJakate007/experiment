// Problem 3.3: Multiple stacks in one array
// Difficulty: Medium

#include <iostream>
using namespace std;
int a[100], top[10], k, sz;

int main() {
    cin >> k >> sz;
    if (k < 1 || k > 10 || sz < 1 || k * sz > 100) {
        cout << "Bad size\n";
        return 0;
    }

    // top = start - 1 means that stack is empty
    for (int i = 0; i < k; i++) {
        top[i] = i * sz - 1;
    }
    int ch, s, x;
    cout << "MENU: 1.Push(stack value) 2.Pop(stack) 3.Display(stack) 0.Exit\n";
    while (cin >> ch && ch != 0) {
        cin >> s;
        if (ch == 1) {
            cin >> x;
        }
        if (s < 0 || s >= k) {
            cout << "No such stack\n";
            continue;
        }
        if (ch == 1) {
            if (top[s] == (s + 1) * sz - 1) {
                cout << "Overflow\n";
            } else {
                a[++top[s]] = x;
            }
        } else if (ch == 2) {
            if (top[s] < s * sz) {
                cout << "Underflow\n";
            } else {
                cout << "Popped " << a[top[s]--] << endl;
            }
        } else {
            cout << "Stack " << s << ":";
            for (int i = s * sz; i <= top[s]; i++) {
                cout << " " << a[i];
            }
            cout << endl;
        }
    }
}
