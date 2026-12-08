// Problem 3.4: Balanced parentheses
// Difficulty: Easy

#include <iostream>
#include <string>
#include <stack>
using namespace std;

// Each closing bracket must match the top
bool isBalanced(string text) {
    stack<char> s;
    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(c);
        } else {
            if (s.empty()) {
                return false;
            }
            if (c == ')' && s.top() != '(') {
                return false;
            }
            if (c == ']' && s.top() != '[') {
                return false;
            }
            if (c == '}' && s.top() != '{') {
                return false;
            }
            s.pop();
        }
    }
    return s.empty();
}

int main() {
    string text;
    while (cin >> text) {
        if (isBalanced(text)) {
            cout << text << " : Balanced" << endl;
        } else {
            cout << text << " : Not balanced" << endl;
        }
    }
}
