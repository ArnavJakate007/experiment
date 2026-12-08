// Assignment 3, Problem 4: Balanced parentheses

#include <iostream>
using namespace std;

// Each closing bracket must match the top of the stack
bool isBalanced(char text[]) {
    char st[100];
    int top = -1;
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c == '(' || c == '[' || c == '{') {
            st[++top] = c;
        } else {
            if (top == -1) {
                return false;
            }
            if (c == ')' && st[top] != '(') {
                return false;
            }
            if (c == ']' && st[top] != '[') {
                return false;
            }
            if (c == '}' && st[top] != '{') {
                return false;
            }
            top--;
        }
    }
    return top == -1;
}

int main() {
    char text[100];
    while (cin >> text) {
        if (isBalanced(text)) {
            cout << text << " : Balanced" << endl;
        } else {
            cout << text << " : Not balanced" << endl;
        }
    }
    return 0;
}
