#include <bits/stdc++.h>
using namespace std;

struct Aresta {
    int para;
    long long cap;  // quanto ainda cabe
};

int n, m;
vector<Aresta> arestas;     // a volta da aresta i é a i ^ 1
vector<vector<int>> adj;    // índices das arestas que saem de cada vértice
vector<int> nivel, proxima;

void liga(int a, int b, long long c) {
    adj[a].push_back(arestas.size());
    arestas.push_back({b, c});
    adj[b].push_back(arestas.size());
    arestas.push_back({a, 0});
}

// Níveis de uma BFS só por arestas em que ainda cabe algo.
bool bfs(int s, int t) {
    nivel.assign(n + 1, -1);
    queue<int> fila;
    nivel[s] = 0;
    fila.push(s);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int i : adj[u]) {
            auto [v, cap] = arestas[i];
            if (cap > 0 && nivel[v] == -1) {
                nivel[v] = nivel[u] + 1;
                fila.push(v);
            }
        }
    }
    return nivel[t] != -1;
}

// Envia até f de u para t, descendo um nível por aresta.
long long dfs(int u, int t, long long f) {
    if (u == t || f == 0) return f;
    for (int& p = proxima[u]; p < (int)adj[u].size(); p++) {
        int i = adj[u][p], v = arestas[i].para;
        if (nivel[v] != nivel[u] + 1) continue;
        long long x = dfs(v, t, min(f, arestas[i].cap));
        if (x > 0) {
            arestas[i].cap -= x;
            arestas[i ^ 1].cap += x;
            return x;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.resize(n + 1);
    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;
        liga(a, b, c);
    }
    long long total = 0;
    while (n > 1 && bfs(1, n)) {
        proxima.assign(n + 1, 0);
        while (long long x = dfs(1, n, LLONG_MAX)) total += x;
    }
    cout << total << '\n';
}
