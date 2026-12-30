#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, inv;  // inv: as setas ao contrário
vector<int> ordem;             // vértices na ordem em que terminam
vector<int> comp;              // componente de cada vértice; 0 = sem
vector<bool> visto;

void dfs1(int u) {
    visto[u] = true;
    for (int v : adj[u])
        if (!visto[v]) dfs1(v);
    ordem.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : inv[u])
        if (comp[v] == 0) dfs2(v, c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    inv.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        inv[b].push_back(a);
    }

    visto.assign(n + 1, false);
    comp.assign(n + 1, 0);
    for (int v = 1; v <= n; v++)
        if (!visto[v]) dfs1(v);
    // Do último a terminar ao primeiro, no grafo invertido.
    int reinos = 0;
    for (int i = n - 1; i >= 0; i--)
        if (comp[ordem[i]] == 0) dfs2(ordem[i], ++reinos);

    cout << reinos << '\n';
    for (int v = 1; v <= n; v++) cout << comp[v] << ' ';
    cout << '\n';
}
