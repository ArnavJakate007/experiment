// Assignment 3, Problem 5: Postfix evaluation

#include <iostream>
using namespace std;

int main() {
    char exp[100];
    cin >> exp;
    int st[100];
    int top = -1;

    // Push digits; operators use the top two values
    for (int i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];
        if (c >= '0' && c <= '9') {
            st[++top] = c - '0';
        } else {
            if (top < 1) {
                cout << "Invalid expression\n";
                return 0;
            }
            int b = st[top--];
            int a = st[top--];
            if (c == '+') {
                st[++top] = a + b;
            } else if (c == '-') {
                st[++top] = a - b;
            } else if (c == '*') {
                st[++top] = a * b;
            } else if (c == '/' && b != 0) {
                st[++top] = a / b;
            } else {
                cout << "Bad operator or divide by zero\n";
                return 0;
            }
        }
        cout << c << " -> top " << st[top] << endl;
    }
    if (top == 0) {
        cout << "Result: " << st[top] << endl;
    } else {
        cout << "Invalid expression\n";
    }
    return 0;
}
