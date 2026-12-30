// SBC 2026 E (Edição de Rede): cada enlace que muda custa 1 se o antigo e o
// novo têm uma ponta em comum, e 2 se não têm. Emparelhamento máximo.
// Cole aqui o Hopcroft-Karp do capítulo de fluxo
#include "capitulos/09-fluxo-e-emparelhamento/codigos/hopcroft-karp.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m1, m2;
    cin >> n >> m1 >> m2;
    set<pii> a, b;
    for (int i = 0; i < m1 + m2; i++) {
        int u, v;
        cin >> u >> v;
        (i < m1 ? a : b).insert(minmax(u, v));
    }
    vector<pii> sai, entra;
    set_difference(all(a), all(b), back_inserter(sai));
    set_difference(all(b), all(a), back_inserter(entra));
    int d = m1 == m2 ? sz(sai) : 0;
    vector<vi> adj(d);
    for (int i = 0; i < d; i++)
        for (int j = 0; j < d; j++) {
            auto [u, v] = sai[i];
            auto [x, y] = entra[j];
            if (u == x || u == y || v == x || v == y) adj[i].push_back(j);
        }
    int par = HopcroftKarp(d, d, adj).resolve();
    cout << (m1 != m2 ? -1 : 2 * d - par) << '\n';
}
