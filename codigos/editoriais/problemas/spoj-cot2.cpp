#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> peso(n + 1);
    for (int v = 1; v <= n; v++) cin >> peso[v];
    vector<int> valores(peso.begin() + 1, peso.end());
    sort(valores.begin(), valores.end());
    for (int v = 1; v <= n; v++)  // compressão
        peso[v] = lower_bound(valores.begin(), valores.end(), peso[v])
                  - valores.begin();
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // DFS sem recursão: cada vértice aparece na entrada e na saída
    const int LOG = 17;
    vector<int> entra(n + 1), sai(n + 1), prof(n + 1, 0), prox(n + 1, 0);
    vector<array<int, LOG>> pai(n + 1);
    pai[1].fill(1);
    vector<int> ordem, pilha = {1};
    ordem.reserve(2 * n);
    while (!pilha.empty()) {
        int v = pilha.back();
        if (prox[v] == 0) {
            entra[v] = ordem.size();
            ordem.push_back(v);
        }
        if (prox[v] < (int)adj[v].size()) {
            int f = adj[v][prox[v]++];
            if (f == pai[v][0]) continue;
            prof[f] = prof[v] + 1;
            pai[f][0] = v;
            for (int j = 1; j < LOG; j++) pai[f][j] = pai[pai[f][j - 1]][j - 1];
            pilha.push_back(f);
        } else {
            sai[v] = ordem.size();
            ordem.push_back(v);
            pilha.pop_back();
        }
    }
    auto lca = [&](int u, int v) {
        if (prof[u] < prof[v]) swap(u, v);
        for (int j = LOG - 1; j >= 0; j--)
            if (prof[u] - (1 << j) >= prof[v]) u = pai[u][j];
        if (u == v) return u;
        for (int j = LOG - 1; j >= 0; j--)
            if (pai[u][j] != pai[v][j]) {
                u = pai[u][j];
                v = pai[v][j];
            }
        return pai[u][0];
    };

    struct Pedido { int l, r, extra, id; };
    vector<Pedido> pedidos;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (entra[u] > entra[v]) swap(u, v);
        int c = lca(u, v);
        if (c == u) pedidos.push_back({entra[u], entra[v], 0, i});
        else pedidos.push_back({sai[u], entra[v], c, i});
    }
    int bloco = max(1, int(2 * n / sqrt(m + 1.0)));
    sort(pedidos.begin(), pedidos.end(),
         [&](const Pedido& a, const Pedido& b) {
             int ba = a.l / bloco, bb = b.l / bloco;
             if (ba != bb) return ba < bb;
             return ba % 2 ? a.r > b.r : a.r < b.r;
         });

    vector<int> vezes(n, 0);  // quantas vezes cada peso está no caminho
    vector<char> dentro(n + 1, 0);
    int distintos = 0;
    auto alternar = [&](int v) {  // entra se está fora, sai se está dentro
        if (dentro[v]) distintos -= --vezes[peso[v]] == 0;
        else distintos += vezes[peso[v]]++ == 0;
        dentro[v] ^= 1;
    };
    vector<int> resp(m);
    int l = 0, r = -1;
    for (auto& p : pedidos) {
        while (l > p.l) alternar(ordem[--l]);
        while (r < p.r) alternar(ordem[++r]);
        while (l < p.l) alternar(ordem[l++]);
        while (r > p.r) alternar(ordem[r--]);
        if (p.extra) alternar(p.extra);
        resp[p.id] = distintos;
        if (p.extra) alternar(p.extra);
    }
    for (int x : resp) cout << x << '\n';
}
