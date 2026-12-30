// Conectividade dinâmica offline: arestas são inseridas e removidas, e
// após cada evento queremos o número de componentes. Cada aresta vive num
// intervalo de tempo; ela é guardada nos O(log q) nós de uma segment tree
// sobre o tempo que cobrem esse intervalo, e uma DFS na árvore une ao
// descer e desfaz ao subir. O((n + q) log q log n).
// eventos[i] = {tipo, u, v}: tipo 1 insere, 0 remove (a aresta existe).
// Devolve componentes após cada evento. Requer o DSU com rollback.
#include "dsu-rollback.cpp"

vi conectividade(int n, const vector<array<int, 3>>& eventos) {
    int q = sz(eventos);
    vector<vector<pii>> seg(4 * max(q, 1));
    function<void(int, int, int, int, int, pii)> poe =
        [&](int no, int l, int r, int ql, int qr, pii e) {
            if (qr < l || r < ql) return;
            if (ql <= l && r <= qr) { seg[no].push_back(e); return; }
            int m = (l + r) / 2;
            poe(2 * no, l, m, ql, qr, e);
            poe(2 * no + 1, m + 1, r, ql, qr, e);
        };
    map<pii, int> inicio;                          // aresta -> tempo de inserção
    for (int i = 0; i < q; i++) {
        auto [tipo, u, v] = eventos[i];
        pii e = {min(u, v), max(u, v)};
        if (tipo == 1) inicio[e] = i;
        else poe(1, 0, q - 1, inicio[e], i - 1, e), inicio.erase(e);
    }
    for (auto [e, i] : inicio) poe(1, 0, q - 1, i, q - 1, e);
    DSURollback d(n);
    vi res(q);
    function<void(int, int, int)> dfs = [&](int no, int l, int r) {
        int t = d.momento();
        for (auto [u, v] : seg[no]) d.unir(u, v);
        if (l == r) res[l] = d.componentes;
        else {
            int m = (l + r) / 2;
            dfs(2 * no, l, m), dfs(2 * no + 1, m + 1, r);
        }
        d.desfaz(t);
    };
    if (q > 0) dfs(1, 0, q - 1);
    return res;
}
