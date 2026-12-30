#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2023 M (Meeting Point): Dijkstra a partir de P e, em ordem de
// distância, quem é alcançado por um caminho mínimo sem passar por G.
// O((N + M) log N).

// Dijkstra: menores distâncias a partir de s, com pesos NÃO negativos.
// adj[u] = lista de {v, peso}. O((n + m) log n).
// dist = INF se inalcançável; pai[v] permite refazer o caminho.
const ll INF = LLONG_MAX;

pair<vll, vi> dijkstra(const vector<vector<pair<int, ll>>>& adj, int s) {
    int n = sz(adj);
    vll dist(n, INF);
    vi pai(n, -1);
    priority_queue<pll, vector<pll>, greater<pll>> pq;  // {dist, vértice}
    dist[s] = 0, pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;      // entrada velha: u já foi fechado
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w, pai[v] = u;
                pq.push({dist[v], v});
            }
    }
    return {dist, pai};
}

vi refaz_caminho(const vi& pai, int t) {    // s -> t, a partir de pai
    vi c;
    for (int v = t; v != -1; v = pai[v]) c.push_back(v);
    reverse(all(c));
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p, g;
    cin >> n >> m >> p >> g;
    p--, g--;
    vector<vector<pair<int, ll>>> adj(n);
    while (m--) {
        int u, v, d;
        cin >> u >> v >> d;
        u--, v--;
        adj[u].push_back({v, d}), adj[v].push_back({u, d});
    }
    vll dist = dijkstra(adj, p).first;
    vi ordem(n);
    iota(all(ordem), 0);
    sort(all(ordem), [&](int a, int b) { return dist[a] < dist[b]; });
    vector<bool> evita(n, false);         // há caminho mínimo sem G
    evita[p] = true;
    for (int u : ordem) {
        if (!evita[u]) continue;
        for (auto [v, d] : adj[u])
            if (v != g && dist[u] + d == dist[v]) evita[v] = true;
    }
    bool achou = false;
    for (int v = 0; v < n; v++)
        if (dist[v] == 2 * dist[g] && !evita[v])
            cout << (achou ? " " : "") << v + 1, achou = true;
    cout << (achou ? "\n" : "*\n");
}
