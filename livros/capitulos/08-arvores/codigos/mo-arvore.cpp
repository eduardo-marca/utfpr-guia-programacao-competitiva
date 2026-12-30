// Mo em árvores: responde offline q consultas sobre o caminho u-v.
// Sequência de 2n posições (entrada st[v] e saída en[v] de cada vértice
// numa DFS); o caminho é o conjunto dos vértices que aparecem UMA vez em
// [st[u], st[v]] (u ancestral de v) ou em [en[u], st[v]] mais o LCA.
// Exemplo: nº de valores distintos no caminho (SPOJ COT2). Valores
// em [0, n). O((n + q) sqrt(n)) passos + O(q log n) dos LCAs.
#include "lca.cpp"
vi mo_arvore(const vector<vi>& adj, const vi& val, const vector<pii>& qs) {
    int n = sz(adj), q = sz(qs);
    LCA L(adj);
    vi st(n), en(n), seq, pos(n, 0), pai(n, -1), pilha = {0};
    st[0] = 0, seq.push_back(0);
    while (!pilha.empty()) {                    // DFS iterativa
        int u = pilha.back();
        if (pos[u] == sz(adj[u])) {
            en[u] = sz(seq), seq.push_back(u), pilha.pop_back();
            continue;
        }
        int v = adj[u][pos[u]++];
        if (v == pai[u]) continue;
        pai[v] = u, st[v] = sz(seq), seq.push_back(v), pilha.push_back(v);
    }
    vector<array<int, 3>> iv(q);                // {l, r, lca extra ou -1}
    for (int i = 0; i < q; i++) {
        auto [u, v] = qs[i];
        if (st[u] > st[v]) swap(u, v);
        int w = L.lca(u, v);
        iv[i] = w == u ? array<int, 3>{st[u], st[v], -1}
                       : array<int, 3>{en[u], st[v], w};
    }
    int B = max(1, (int)(2 * n / sqrt(max(q, 1))));
    vi ord(q), res(q), cnt(n, 0);
    iota(all(ord), 0);
    sort(all(ord), [&](int x, int y) {
        int bx = iv[x][0] / B, by = iv[y][0] / B;
        if (bx != by) return bx < by;
        return bx & 1 ? iv[x][1] > iv[y][1] : iv[x][1] < iv[y][1];
    });
    vector<char> dentro(n, 0);
    int distintos = 0, Lp = 0, Rp = -1;
    auto alterna = [&](int u) {                 // u entra ou sai do conjunto
        if ((dentro[u] ^= 1)) { if (cnt[val[u]]++ == 0) distintos++; }
        else if (--cnt[val[u]] == 0) distintos--;
    };
    for (int id : ord) {
        auto [l, r, w] = iv[id];
        while (Rp < r) alterna(seq[++Rp]);
        while (Lp > l) alterna(seq[--Lp]);
        while (Rp > r) alterna(seq[Rp--]);
        while (Lp < l) alterna(seq[Lp++]);
        if (w != -1) alterna(w);
        res[id] = distintos;
        if (w != -1) alterna(w);
    }
    return res;
}
