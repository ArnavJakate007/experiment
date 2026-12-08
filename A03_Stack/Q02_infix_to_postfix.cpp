// Assignment 3, Problem 2: Infix to postfix with step table

#include <iostream>
using namespace std;

char st[100];   // stack of operators
int top = -1;
char post[100]; // postfix output
int k = 0;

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

bool isLetterOrDigit(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

// Print one row of the step table
void printRow(char c) {
    cout << c << "\t";
    for (int i = 0; i <= top; i++) {
        cout << st[i];
    }
    post[k] = '\0';
    cout << "\t" << post << endl;
}

int main() {
    char infix[100];
    cin >> infix;
    cout << "Symbol\tStack\tOutput\n";
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isLetterOrDigit(c)) {
            post[k++] = c;
        } else if (c == '(') {
            st[++top] = c;
        } else if (c == ')') {
            while (top >= 0 && st[top] != '(') {
                post[k++] = st[top--];
            }
            if (top < 0) {
                cout << "Unbalanced\n";
                return 0;
            }
            top--; // remove '('
        } else if (priority(c) > 0) {
            // Pop operators with higher priority (or equal, except for ^)
            while (top >= 0 && (priority(st[top]) > priority(c) ||
                                (priority(st[top]) == priority(c) && c != '^'))) {
                post[k++] = st[top--];
            }
            st[++top] = c;
        } else {
            cout << "Bad symbol\n";
            return 0;
        }
        printRow(c);
    }
    while (top >= 0) {
        if (st[top] == '(') {
            cout << "Unbalanced\n";
            return 0;
        }
        post[k++] = st[top--];
    }
    post[k] = '\0';
    cout << "Postfix: " << post << endl;
    return 0;
}
