#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    // O "r" entra sempre; o "e", só se a palavra ainda não termina com ele.
    if (s.back() != 'e') s += 'e';
    s += 'r';
    cout << s << '\n';
}
