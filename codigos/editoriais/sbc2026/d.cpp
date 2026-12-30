#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2026 D (Dragões em Harmonia): quantas simetrias do retângulo (4) ou
// do quadrado (8) deixam o terreno igual. O(NM).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (auto& s : g) cin >> s;
    auto gira = [](const vector<string>& a) {      // 90 graus
        int n = sz(a), m = sz(a[0]);
        vector<string> b(m, string(n, ' '));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) b[j][n - 1 - i] = a[i][j];
        return b;
    };
    int r = 0;
    vector<string> a = g;
    for (int lado = 0; lado < 2; lado++) {
        for (int k = 0; k < 4; k++) {
            r += a == g;                 // com N != M, 90 graus nunca serve
            a = gira(a);
        }
        for (auto& s : a) reverse(all(s));         // vira a folha
    }
    cout << r << '\n';
}
