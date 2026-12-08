// Problem 3.5: Postfix evaluation
// Difficulty: Easy

#include <iostream>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

int main() {
    string expression;
    cin >> expression;
    stack<int> s;

    // Push digits; operators use the top two values
    for (char c : expression) {
        if (isdigit(c)) {
            s.push(c - '0');
        } else {
            if (s.size() < 2) {
                cout << "Invalid expression\n";
                return 0;
            }
            int b = s.top();
            s.pop();
            int a = s.top();
            s.pop();
            if (c == '+') {
                s.push(a + b);
            } else if (c == '-') {
                s.push(a - b);
            } else if (c == '*') {
                s.push(a * b);
            } else if (c == '/' && b != 0) {
                s.push(a / b);
            } else {
                cout << "Bad operator or divide by zero\n";
                return 0;
            }
        }
        cout << c << " -> top " << s.top() << endl;
    }
    if (s.size() == 1) {
        cout << "Result: " << s.top() << endl;
    } else {
        cout << "Invalid expression\n";
    }
}
