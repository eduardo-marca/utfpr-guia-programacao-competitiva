#include <bits/stdc++.h>
using namespace std;

// Algarismos de v na base b, em ordem crescente.
string algarismos(int v, int b) {
    string t;
    for (; v > 0; v /= b) t += char('0' + v % b);
    sort(t.begin(), t.end());
    return t;
}

int main() {
    string s;
    int b;
    cin >> s >> b;

    sort(s.begin(), s.end());  // next_permutation começa da menor ordem
    const string ordenada = s;
    do {
        if (s[0] == '0') continue;  // zero à esquerda
        int v = stoi(s);
        if (algarismos(v, b) == ordenada) cout << v << '\n';
    } while (next_permutation(s.begin(), s.end()));
}
