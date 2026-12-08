// Assignment 1, Problem 1: String operations without string library

#include <iostream>
using namespace std;

// Count characters until '\0'
int len(char s[]) {
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

// Copy s into d (including '\0')
void copyStr(char d[], char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';
}

// Reverse by swapping both ends
void rev(char s[]) {
    int i = 0, j = len(s) - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++;
        j--;
    }
}

// Add b at the end of a
void cat(char a[], char b[]) {
    int n = len(a);
    copyStr(a + n, b);
}

int main() {
    char a[200], b[100], c[200];
    cin >> a >> b;
    cout << "Length: " << len(a) << endl;
    copyStr(c, a);
    cout << "Copy: " << c << endl;
    rev(c);
    cout << "Reverse: " << c << endl;
    cat(a, b);
    cout << "Concat: " << a << endl;
    return 0;
}
