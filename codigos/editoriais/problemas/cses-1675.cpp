#include <bits/stdc++.h>
using namespace std;

vector<int> pai;

// Representante do grupo de v.
int acha(int v) {
    while (pai[v] != v) {
        pai[v] = pai[pai[v]];  // encurta o caminho para as próximas buscas
        v = pai[v];
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> estradas(m);  // (custo, a, b)
    for (auto& [c, a, b] : estradas) cin >> a >> b >> c;
    sort(estradas.begin(), estradas.end());

    pai.resize(n + 1);
    iota(pai.begin(), pai.end(), 0);  // cada cidade começa sozinha

    long long total = 0;
    int grupos = n;
    for (auto [c, a, b] : estradas) {
        int x = acha(a), y = acha(b);
        if (x == y) continue;  // já estão ligadas: a estrada seria inútil
        pai[x] = y;
        total += c;
        grupos--;
    }
    if (grupos == 1) cout << total << '\n';
    else cout << "IMPOSSIBLE\n";
}
