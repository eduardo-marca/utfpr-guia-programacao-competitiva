#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Aresta { int para, cap; };
    vector<Aresta> e;        // a aresta i e a volta dela, i ^ 1
    vector<vector<int>> adj;
    vector<int> nivel, prox;
    Dinic(int n) : adj(n), nivel(n), prox(n) {}

    void liga(int a, int b, int cap) {
        adj[a].push_back(e.size());
        e.push_back({b, cap});
        adj[b].push_back(e.size());
        e.push_back({a, 0});
    }
    bool bfs(int s, int t) {
        fill(nivel.begin(), nivel.end(), -1);
        nivel[s] = 0;
        queue<int> fila;
        fila.push(s);
        while (!fila.empty()) {
            int u = fila.front();
            fila.pop();
            for (int i : adj[u])
                if (e[i].cap > 0 && nivel[e[i].para] < 0) {
                    nivel[e[i].para] = nivel[u] + 1;
                    fila.push(e[i].para);
                }
        }
        return nivel[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int& k = prox[u]; k < (int)adj[u].size(); k++) {
            int i = adj[u][k], v = e[i].para;
            if (e[i].cap == 0 || nivel[v] != nivel[u] + 1) continue;
            int passou = dfs(v, t, min(f, e[i].cap));
            if (passou > 0) {
                e[i].cap -= passou;
                e[i ^ 1].cap += passou;
                return passou;
            }
        }
        return 0;
    }
    int fluxo(int s, int t) {
        int total = 0;
        while (bfs(s, t)) {
            fill(prox.begin(), prox.end(), 0);
            while (int f = dfs(s, t, INT_MAX)) total += f;
        }
        return total;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p, r, c;
    cin >> p >> r >> c;
    vector<int> demanda(p + 1), estoque(r + 1);
    for (int i = 1; i <= p; i++) cin >> demanda[i];
    for (int j = 1; j <= r; j++) cin >> estoque[j];
    vector<array<int, 3>> rotas(c);  // {tempo, posto, refinaria}
    for (auto& [t, i, j] : rotas) cin >> i >> j >> t;
    int precisa = accumulate(demanda.begin(), demanda.end(), 0);

    // Dá para abastecer tudo só com viagens de tempo até limite?
    auto possivel = [&](int limite) {
        int s = 0, d = p + r + 1;
        Dinic g(p + r + 2);
        for (int j = 1; j <= r; j++) g.liga(s, p + j, estoque[j]);
        for (int i = 1; i <= p; i++) g.liga(i, d, demanda[i]);
        for (auto [t, i, j] : rotas)
            if (t <= limite) g.liga(p + j, i, demanda[i]);
        return g.fluxo(s, d) == precisa;
    };

    const int MAIOR = 1'000'000;
    if (!possivel(MAIOR)) {
        cout << -1 << '\n';
        return 0;
    }
    int lo = 0, hi = MAIOR;  // lo não dá, hi dá
    while (hi - lo > 1) {
        int meio = (lo + hi) / 2;
        if (possivel(meio)) hi = meio;
        else lo = meio;
    }
    cout << hi << '\n';
}
