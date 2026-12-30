#include <bits/stdc++.h>
using namespace std;

// Distância de s a todos os vértices da árvore.
vector<int> bfs(int s, const vector<vector<int>>& adj) {
    vector<int> dist(adj.size(), -1);
    queue<int> fila;
    dist[s] = 0;
    fila.push(s);
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                fila.push(v);
            }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> d1 = bfs(1, adj);
    int ponta = max_element(d1.begin(), d1.end()) - d1.begin();
    vector<int> d2 = bfs(ponta, adj);
    cout << *max_element(d2.begin(), d2.end()) << '\n';
}
