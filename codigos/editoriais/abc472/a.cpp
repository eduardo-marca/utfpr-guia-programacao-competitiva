#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    for (char& c : s)
        if (c != 'A') c = '.';  // a referência altera a própria string
    cout << s << '\n';
}
