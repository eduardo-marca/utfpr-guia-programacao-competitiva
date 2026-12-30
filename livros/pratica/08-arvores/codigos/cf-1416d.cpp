// Graph and Queries: arestas apagadas, de trás para frente, são um Kruskal.
// Cada componente vira um intervalo de folhas. O((m + q) log).
// Cole aqui a ReconstrucaoKruskal da apostila (reconstrucao-kruskal.cpp).
#include "capitulos/08-arvores/codigos/reconstrucao-kruskal.cpp"

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vi p(n), tipo(q), x(q);
    for (int& v : p) cin >> v;
    vector<tuple<ll, int, int>> ar(m);
    for (auto& [w, u, v] : ar) cin >> u >> v, u--, v--, w = 0;
    for (int i = 0; i < q; i++) {
        cin >> tipo[i] >> x[i], x[i]--;
        if (tipo[i] == 2) get<0>(ar[x[i]]) = q - i;     // apagada antes,
    }                                                   // peso maior
    ReconstrucaoKruskal K(n, ar);
    vi st(2 * n), onde(n + 1);          // máximo, na ordem das folhas
    for (int i = 0; i < n; i++)
        st[n + i] = p[K.folhas[i]], onde[st[n + i]] = i;
    for (int i = n - 1; i > 0; i--) st[i] = max(st[2 * i], st[2 * i + 1]);
    for (int i = 0; i < q; i++) {
        if (tipo[i] == 2) continue;
        auto [l, r] = K.componente(x[i], q - i);        // ainda existem
        int best = 0;
        for (int a = l + n, b = r + n; a < b; a /= 2, b /= 2) {
            if (a & 1) best = max(best, st[a++]);
            if (b & 1) best = max(best, st[--b]);
        }
        cout << best << "\n";
        if (best == 0) continue;
        int a = onde[best] + n;
        for (st[a] = 0; a /= 2;) st[a] = max(st[2 * a], st[2 * a + 1]);
    }
}
