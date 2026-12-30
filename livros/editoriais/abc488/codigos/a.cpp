#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t, u;
    cin >> s >> t >> u;

    // A primeira letra de U tem que vir de S e a segunda, de T.
    // As duas escolhas são independentes.
    bool primeira = (s[0] == u[0] || s[1] == u[0]);
    bool segunda = (t[0] == u[1] || t[1] == u[1]);

    cout << (primeira && segunda ? "Yes" : "No") << '\n';
}
