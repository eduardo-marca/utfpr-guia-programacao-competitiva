#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// Final 2024 G (Grand Glory Race): S conquista um prefixo do caminho até T.
// Rerooting dá a folha que chega primeiro por cada aresta; busca binária no
// caminho com ancestrais em potências de 2. O((N + Q) log^2 N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<pii>> adj(n);
    for (int i = 1; i < n; i++) {
        int u, v, l;
        cin >> u >> v >> l;
        u--, v--;
        adj[u].push_back({v, l}), adj[v].push_back({u, l});
    }
    const pii INF = {2e9, 0};                      // (distância, folha)
    vi pai(n, 0), peso(n, 0), prof(n, 0), ordem = {0};
    for (int i = 0; i < sz(ordem); i++) {
        int v = ordem[i];
        for (auto [u, l] : adj[v])
            if (u != pai[v] || v == 0)
                pai[u] = v, peso[u] = l, prof[u] = prof[v] + 1,
                ordem.push_back(u);
    }
    // baixo[v]: melhor folha na subárvore de v, medida em v.
    // cima[v]: melhor folha fora dela, medida no pai de v.
    vector<pii> baixo(n, INF), cima(n, INF);
    auto soma = [](pii a, int l) { return pii(a.first + l, a.second); };
    for (int v = 0; v < n; v++)
        if (sz(adj[v]) == 1) baixo[v] = {0, v};
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i];
        baixo[pai[v]] = min(baixo[pai[v]], soma(baixo[v], peso[v]));
    }
    for (int v : ordem) {
        pii m1 = INF, m2 = INF;                    // duas melhores em v
        auto poe = [&](pii a) {
            if (a < m1) m2 = m1, m1 = a;
            else if (a < m2) m2 = a;
        };
        if (sz(adj[v]) == 1) poe({0, v});
        if (v) poe(soma(cima[v], peso[v]));
        for (auto [u, l] : adj[v])
            if (!v || u != pai[v]) poe(soma(baixo[u], l));
        for (auto [u, l] : adj[v])
            if (!v || u != pai[v])
                cima[u] = soma(baixo[u], l) == m1 ? m2 : m1;
    }
    vector<vi> anc(17, pai);
    for (int j = 1; j < 17; j++)
        for (int v = 0; v < n; v++) anc[j][v] = anc[j - 1][anc[j - 1][v]];
    auto sobe = [&](int v, int k) {
        for (int j = 0; j < 17; j++)
            if (k >> j & 1) v = anc[j][v];
        return v;
    };
    int q;
    cin >> q;
    while (q--) {
        int s, t;
        cin >> s >> t;
        s--, t--;
        int a = s, b = t;                          // LCA
        if (prof[a] > prof[b]) a = sobe(a, prof[a] - prof[b]);
        else b = sobe(b, prof[b] - prof[a]);
        for (int j = 16; j >= 0; j--)
            if (anc[j][a] != anc[j][b]) a = anc[j][a], b = anc[j][b];
        int c = a == b ? a : pai[a];
        int x = prof[s] - prof[c], d = x + prof[t] - prof[c];
        // S vence no k-ésimo vértice do caminho (0 = s, d = t)?
        auto vence = [&](int k) {
            if (k == d) {
                pii m = baixo[t];
                if (t) m = min(m, soma(cima[t], peso[t]));
                return m.second == s;
            }
            if (k < x) return baixo[sobe(s, k)].second == s;
            return cima[sobe(t, d - k - 1)].second == s;
        };
        int lo = 0, hi = d + 1;                    // vence(lo), !vence(hi)
        while (hi - lo > 1) {
            int m = (lo + hi) / 2;
            (vence(m) ? lo : hi) = m;
        }
        cout << hi << '\n';
    }
}
