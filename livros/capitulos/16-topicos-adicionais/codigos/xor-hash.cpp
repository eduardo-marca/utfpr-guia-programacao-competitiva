// XOR hashing: cada valor (ou aresta) recebe um número aleatório de 64
// bits, e um conjunto vale o XOR dos números dos seus elementos; quem
// aparece um número par de vezes se cancela. Erro ~2^-64 por comparação.
// subvetores_pares: nº de subvetores em que todo valor aparece um nº par
// de vezes. O(n log n).
// rotulos_corte: grafo conexo (0..n-1), multiarestas e laços permitidos.
// Aresta e é ponte <=> rot[e] == 0; duas arestas e != f que não são pontes
// desconectam o grafo juntas <=> rot[e] == rot[f]. O(n + m).
// Requer aleatorio.cpp (rng).
#include "aleatorio.cpp"
ll subvetores_pares(const vll& a) {
    map<ll, ull> h;                             // valor -> número aleatório
    map<ull, ll> vistos;                        // XOR de prefixo -> contagem
    ull x = 0;
    ll res = 0;
    vistos[0] = 1;
    for (ll v : a) {
        auto it = h.find(v);
        if (it == h.end()) it = h.emplace(v, rng()).first;
        x ^= it->second;
        res += vistos[x]++;                     // prefixos iguais: subvetor par
    }
    return res;
}
vector<ull> rotulos_corte(int n, const vector<pii>& es) {
    vector<vector<pii>> adj(n);
    for (int i = 0; i < sz(es); i++) {
        adj[es[i].first].push_back({es[i].second, i});
        adj[es[i].second].push_back({es[i].first, i});
    }
    vector<ull> rot(sz(es), 0), sub(n, 0);
    vi pai_e(n, -2), ordem = {0};               // BFS: árvore geradora
    pai_e[0] = -1;
    for (int i = 0; i < sz(ordem); i++)
        for (auto [v, id] : adj[ordem[i]])
            if (pai_e[v] == -2) pai_e[v] = id, ordem.push_back(v);
    for (int i = 0; i < sz(es); i++) {          // arestas fora da árvore
        auto [u, v] = es[i];
        if (pai_e[u] == i || pai_e[v] == i) continue;
        rot[i] = rng();
        sub[u] ^= rot[i], sub[v] ^= rot[i];
    }
    for (int i = n - 1; i > 0; i--) {           // XOR da subárvore de v
        int v = ordem[i], id = pai_e[v];
        rot[id] = sub[v];
        sub[es[id].first ^ es[id].second ^ v] ^= sub[v];    // sobe ao pai
    }
    return rot;
}
