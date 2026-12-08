// Problem 1.1: String operations without string library
// Difficulty: Easy

#include <iostream>
using namespace std;

// Count characters until the terminating '\0'
int len(const char s[]) {
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

// Copy including the '\0'
void copyStr(char d[], const char s[]) {
    int i = 0;
    while ((d[i] = s[i]) != '\0') {
        i++;
    }
}

// Swap from both ends toward the middle
void rev(char s[]) {
    for (int i = 0, j = len(s) - 1; i < j; i++, j--) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
    }
}

// Concatenation = copy b to the end of a
void cat(char a[], const char b[]) {
    copyStr(a + len(a), b);
}

int main() {
    char a[200], b[100], c[200];
    cin.width(100);
    cin >> a;
    cin.width(100);
    cin >> b;
    cout << "Length: " << len(a) << endl;
    copyStr(c, a);
    cout << "Copy: " << c << endl;
    rev(c);
    cout << "Reverse: " << c << endl;
    cat(a, b);
    cout << "Concat: " << a << endl;
}
