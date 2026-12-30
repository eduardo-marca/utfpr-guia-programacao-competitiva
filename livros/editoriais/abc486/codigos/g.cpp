#include <bits/stdc++.h>
using namespace std;

// Fluxo de custo mínimo: caminhos mínimos sucessivos, com Dijkstra e
// potenciais. Supõe que todos os custos iniciais são >= 0.
struct FluxoCusto {
    struct Aresta { int para, cap, custo; };
    vector<Aresta> e;  // e[i ^ 1] é a reversa de e[i]
    vector<vector<int>> g;
    FluxoCusto(int n) : g(n) {}

    void add(int u, int v, int cap, int custo) {
        g[u].push_back(e.size()), e.push_back({v, cap, custo});
        g[v].push_back(e.size()), e.push_back({u, 0, -custo});
    }

    // {fluxo máximo de s a t, menor custo desse fluxo}
    pair<int, int> resolve(int s, int t) {
        const int INF = 1e9;
        int n = g.size(), fluxo = 0, total = 0;
        vector<int> pot(n, 0), dist(n), chegou(n);
        while (true) {
            fill(dist.begin(), dist.end(), INF);
            priority_queue<pair<int, int>, vector<pair<int, int>>,
                           greater<>> pq;
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d > dist[u]) continue;
                for (int id : g[u]) {
                    auto [v, cap, custo] = e[id];
                    int nd = d + custo + pot[u] - pot[v];
                    if (cap > 0 && nd < dist[v]) {
                        dist[v] = nd;
                        chegou[v] = id;
                        pq.push({nd, v});
                    }
                }
            }
            if (dist[t] == INF) return {fluxo, total};
            for (int v = 0; v < n; v++) pot[v] += min(dist[v], dist[t]);

            int envia = INF;  // gargalo do caminho encontrado
            for (int v = t; v != s; v = e[chegou[v] ^ 1].para)
                envia = min(envia, e[chegou[v]].cap);
            for (int v = t; v != s; v = e[chegou[v] ^ 1].para) {
                e[chegou[v]].cap -= envia;
                e[chegou[v] ^ 1].cap += envia;
                total += envia * e[chegou[v]].custo;
            }
            fluxo += envia;
        }
    }
};

int resolve(const vector<array<int, 2>>& prox) {
    int n = prox.size();

    // Todo vértice tem arestas de saída, então todos têm de ser
    // alcançáveis a partir do vértice 0.
    vector<int> fila = {0};
    vector<bool> visto(n, false);
    visto[0] = true;
    for (int i = 0; i < (int)fila.size(); i++)
        for (int v : prox[fila[i]])
            if (!visto[v]) visto[v] = true, fila.push_back(v);
    if ((int)fila.size() < n) return -1;

    // sobra[v]: chegadas menos saídas, com cada aresta usada uma vez.
    // O começo do passeio conta como uma chegada ao vértice 0.
    vector<int> sobra(n, -2);
    sobra[0]++;
    for (auto& p : prox)
        for (int v : p) sobra[v]++;

    const int INF = 1e9;
    int s = n, t = n + 1, fim = n + 2, precisa = 0;
    FluxoCusto f(n + 3);
    for (int v = 0; v < n; v++) {
        for (int w : prox[v]) f.add(v, w, INF, 1);  // repetir a aresta
        if (sobra[v] > 0) f.add(s, v, sobra[v], 0), precisa += sobra[v];
        if (sobra[v] < 0) f.add(v, t, -sobra[v], 0);
        f.add(v, fim, 1, 0);  // o passeio pode terminar em v
    }
    f.add(fim, t, 1, 0);  // mas só em um vértice

    auto [fluxo, repetidas] = f.resolve(s, t);
    return fluxo == precisa ? 2 * n + repetidas : -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<array<int, 2>> prox(n);
        for (auto& [a, b] : prox) {
            cin >> a >> b;
            a--, b--;
        }
        cout << resolve(prox) << '\n';
    }
}
