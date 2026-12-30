#include <bits/stdc++.h>
using namespace std;

struct Consulta {
    int l, r, lca, a, b, id;  // lca = -1 se ele já está no trecho
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Ordem em que cada pai vem antes dos filhos, sem recursão.
    vector<int> pai(n, 0), prof(n, 0), ordem = {0};
    for (int i = 0; i < n; i++) {
        int u = ordem[i];
        for (int v : adj[u])
            if (v != pai[u]) {
                pai[v] = u;
                prof[v] = prof[u] + 1;
                ordem.push_back(v);
            }
    }
    vector<int> tam(n, 1);
    for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];

    // Euler tour: v aparece na entrada e na saída, e a sua subárvore ocupa
    // as 2 * tam[v] posições de ent[v] a sai[v].
    vector<int> ent(n), sai(n), livre(n), tour(2 * n);
    for (int u : ordem) {
        ent[u] = u == 0 ? 0 : livre[pai[u]];
        sai[u] = ent[u] + 2 * tam[u] - 1;
        if (u != 0) livre[pai[u]] = sai[u] + 1;
        livre[u] = ent[u] + 1;
        tour[ent[u]] = tour[sai[u]] = u;
    }

    // Menor ancestral comum por binary lifting.
    int LOG = 1;
    while ((1 << LOG) < n) LOG++;
    vector<vector<int>> anc(LOG, vector<int>(n));
    anc[0] = pai;
    for (int k = 1; k < LOG; k++)
        for (int v = 0; v < n; v++) anc[k][v] = anc[k - 1][anc[k - 1][v]];
    auto lca = [&](int u, int v) {
        if (prof[u] < prof[v]) swap(u, v);
        for (int k = LOG - 1; k >= 0; k--)
            if (prof[u] - (1 << k) >= prof[v]) u = anc[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--)
            if (anc[k][u] != anc[k][v]) u = anc[k][u], v = anc[k][v];
        return pai[u];
    };

    // Cada caminho vira um trecho do tour, mais o lca em alguns casos.
    vector<Consulta> cs(q);
    for (int i = 0; i < q; i++) {
        int s, t, a, b;
        cin >> s >> t >> a >> b;
        s--, t--;
        if (ent[s] > ent[t]) swap(s, t);
        int w = lca(s, t);
        if (w == s) cs[i] = {ent[s], ent[t], -1, a, b, i};
        else cs[i] = {sai[s], ent[t], w, a, b, i};
    }

    // Ordem de Mo: blocos de l e, dentro do bloco, r em zigue-zague.
    const int bloco = max(1, int(2 * n / sqrt(q)));
    sort(cs.begin(), cs.end(), [&](const Consulta& p, const Consulta& o) {
        int bp = p.l / bloco, bo = o.l / bloco;
        if (bp != bo) return bp < bo;
        return bp % 2 ? p.r > o.r : p.r < o.r;
    });

    // freq[y]: vértices ativos com o valor y.
    // pelo_menos[k]: quantos valores têm frequência k ou mais (k >= 1).
    vector<int> freq(n + 1, 0), pelo_menos(n + 2, 0), valor(2 * n);
    vector<char> ativo(n, 0);
    for (int i = 0; i < 2 * n; i++) valor[i] = x[tour[i]];
    auto liga = [&](int y) { pelo_menos[++freq[y]]++; };
    auto desliga = [&](int y) { pelo_menos[freq[y]--]--; };
    // Entrar no trecho ou sair dele tem o mesmo efeito: inverter o estado.
    auto inverte = [&](int i) {
        char& at = ativo[tour[i]];
        if (at) desliga(valor[i]);
        else liga(valor[i]);
        at = !at;
    };

    vector<int> resposta(q);
    int l = 0, r = -1;  // trecho atual [l, r], vazio no começo
    for (const auto& c : cs) {
        while (l > c.l) inverte(--l);
        while (r < c.r) inverte(++r);
        while (l < c.l) inverte(l++);
        while (r > c.r) inverte(r--);
        if (c.lca >= 0) liga(x[c.lca]);
        resposta[c.id] = pelo_menos[c.a] - pelo_menos[c.b + 1];
        if (c.lca >= 0) desliga(x[c.lca]);
    }
    for (int v : resposta) cout << v << '\n';
}
