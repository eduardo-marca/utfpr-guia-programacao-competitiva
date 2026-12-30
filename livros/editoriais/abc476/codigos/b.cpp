#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s, t;
    cin >> n >> s >> t;
    bool combina = true;
    for (int i = 0; i < n; i++)
        // Uma posição só estraga tudo se tem letra fixa, e a letra é outra.
        if (t[i] != '*' && t[i] != s[i]) combina = false;
    cout << (combina ? "Yes" : "No") << '\n';
}
