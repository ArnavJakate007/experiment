// Problem 3.2: Infix to postfix with step table
// Difficulty: Medium

#include <iostream>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

// Bigger number = done first
int priority(char op) {
    if (op == '^') {
        return 3;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

// Takes a copy, so the real stack is unchanged
void printStack(stack<char> s) {
    string text = "";
    while (!s.empty()) {
        text = s.top() + text;
        s.pop();
    }
    cout << text;
}

int main() {
    string infix, postfix = "";
    stack<char> s;
    cin >> infix;
    cout << "Symbol\tStack\tOutput\n";
    for (char c : infix) {
        if (isalnum(c)) {
            postfix += c;
        } else if (c == '(') {
            s.push(c);
        } else if (c == ')') {
            while (!s.empty() && s.top() != '(') {
                postfix += s.top();
                s.pop();
            }
            if (s.empty()) {
                cout << "Unbalanced\n";
                return 0;
            }
            s.pop();
        } else if (priority(c) > 0) {
            while (!s.empty() &&
                   (priority(s.top()) > priority(c) ||
                    (priority(s.top()) == priority(c) && c != '^'))) {
                postfix += s.top();
                s.pop();
            }
            s.push(c);
        } else {
            cout << "Bad symbol\n";
            return 0;
        }
        cout << c << "\t";
        printStack(s);
        cout << "\t" << postfix << endl;
    }
    while (!s.empty()) {
        if (s.top() == '(') {
            cout << "Unbalanced\n";
            return 0;
        }
        postfix += s.top();
        s.pop();
    }
    cout << "Postfix: " << postfix << endl;
}
