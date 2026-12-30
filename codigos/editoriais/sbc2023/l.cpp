#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2023 L (Lexicograficamente Agradável): ordena as letras de cada
// classe de posições módulo k. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int k;
    cin >> s >> k;
    for (int r = 0; r < k; r++) {
        string c;
        for (int i = r; i < sz(s); i += k) c += s[i];
        sort(all(c));
        for (int i = r, j = 0; i < sz(s); i += k) s[i] = c[j++];
    }
    cout << s << '\n';
}
