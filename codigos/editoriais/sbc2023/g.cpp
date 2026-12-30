#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2023 G (Grande Tratado da Bytelândia): pontos na borda do fecho
// convexo, incluindo os que ficam no meio de uma aresta. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<array<ll, 3>> p(n);         // x, y, identificador
    for (int i = 0; i < n; i++) {
        cin >> p[i][0] >> p[i][1];
        p[i][2] = i + 1;
    }
    sort(all(p));
    auto vira = [](auto& a, auto& b, auto& c) {   // produto vetorial
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    };
    set<ll> borda;
    for (int lado : {1, -1}) {         // parte de baixo e parte de cima
        vector<array<ll, 3>> h;
        for (auto& q : p) {            // só tira se vira para o lado errado
            while (sz(h) >= 2 && lado * vira(h[sz(h) - 2], h.back(), q) < 0)
                h.pop_back();
            h.push_back(q);
        }
        for (auto& q : h) borda.insert(q[2]);
    }
    string sep;
    for (ll id : borda) cout << sep << id, sep = " ";
    cout << '\n';
}
