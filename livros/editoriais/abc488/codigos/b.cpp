#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    // O set guarda cada letra uma única vez (e em ordem alfabética).
    set<char> letras(s.begin(), s.end());

    for (char c : letras) cout << c;
    cout << '\n';
}
