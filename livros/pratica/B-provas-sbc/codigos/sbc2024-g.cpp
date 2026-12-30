// SBC 2024 G (Geografia dos Rios): nome do rio final depois de cada
// chuva. HLD: em cada cadeia, só O(log V) junções podem trocar o nome.
// O((n + q log V) log n), com V o volume total.
// Cole aqui a HLD da apostila (hld.cpp):
#include "capitulos/08-arvores/codigos/hld.cpp"

struct Seg {                           // soma em intervalo; última posição
    int n;                             // de [l, r] com valor <= 0
    vll mn, lz;
    Seg(int n) : n(n), mn(4 * n, 0), lz(4 * n, 0) {}
    void soma(int l, int r, ll x) { if (l <= r) soma(1, 0, n - 1, l, r, x); }
    void soma(int p, int a, int b, int l, int r, ll x) {
        if (r < a || b < l) return;
        if (l <= a && b <= r) {
            mn[p] += x, lz[p] += x;
            return;
        }
        int m = (a + b) / 2;
        soma(2 * p, a, m, l, r, x), soma(2 * p + 1, m + 1, b, l, r, x);
        mn[p] = min(mn[2 * p], mn[2 * p + 1]) + lz[p];
    }
    pll ultimo(int l, int r) {         // (posição, valor) ou (-1, 0)
        return l <= r ? ultimo(1, 0, n - 1, l, r, 0) : pll(-1, 0);
    }
    pll ultimo(int p, int a, int b, int l, int r, ll ac) {
        if (r < a || b < l || mn[p] + ac > 0) return {-1, 0};
        if (a == b) return {a, mn[p] + ac};
        int m = (a + b) / 2;
        pll d = ultimo(2 * p + 1, m + 1, b, l, r, ac + lz[p]);
        return d.first != -1 ? d : ultimo(2 * p, a, m, l, r, ac + lz[p]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int t = 2 * n - 1;
    vll vol(t);
    for (int i = 0; i < n; i++) cin >> vol[i];
    vector<vi> adj(t);
    for (int i = n; i < t; i++) {
        int a, b;
        cin >> a >> b;
        for (int f : {a - 1, b - 1}) {
            adj[i].push_back(f), adj[f].push_back(i);
            vol[i] += vol[f];
        }
    }
    HLD h(adj, t - 1);
    // dif[junção] = volume do filho pesado - volume do filho leve
    Seg dif(t);
    vi leve(t, -1), fim(t), nome(t), em(t);    // fim e nome: por topo
    for (int v = 0; v < t; v++) {
        em[h.pos[v]] = v;
        if (h.pesado[v] == -1) fim[h.topo[v]] = v;
        for (int f : adj[v])
            if (f != h.pai[v] && f != h.pesado[v]) leve[v] = f;
    }
    for (int v = n; v < t; v++)
        dif.soma(h.pos[v], h.pos[v], vol[h.pesado[v]] - vol[leve[v]]);
    auto recalcula = [&](int topo) {           // de baixo para cima
        int r = fim[topo], p = h.pos[r];
        while (true) {
            auto [q, d] = dif.ultimo(h.pos[topo], p - 1);
            if (q == -1) break;
            int l = leve[em[q]];               // no empate, o menor número
            if (d < 0 || l < h.pesado[em[q]]) r = nome[l];
            p = q;
        }
        nome[topo] = r;
    };
    for (int p = t - 1; p >= 0; p--)           // cadeias de baixo antes
        if (h.topo[em[p]] == em[p]) recalcula(em[p]);
    int raiz = t - 1, q;
    cout << nome[raiz] + 1 << '\n';
    cin >> q;
    while (q--) {
        int v;
        ll x;
        cin >> v >> x;
        for (v--; v != -1; v = h.pai[h.topo[v]]) {
            int topo = h.topo[v];
            dif.soma(h.pos[topo], h.pos[v] - 1, x);
            recalcula(topo);
            int p = h.pai[topo];               // aqui, topo é filho leve
            if (p != -1) dif.soma(h.pos[p], h.pos[p], -x);
        }
        cout << nome[raiz] + 1 << '\n';
    }
}
