#include <bits/stdc++.h>
using namespace std;

const int N = 50001;
int n, m, q;
vector<int> adj[N];
int comp[N], baixo[N], ordem[N], relogio = 0, comps = 0;
vector<int> pilha, dag[N];

void dfs(int u) {  // Tarjan
    ordem[u] = baixo[u] = ++relogio;
    pilha.push_back(u);
    for (int v : adj[u]) {
        if (ordem[v] == 0) dfs(v);
        if (comp[v] == -1) baixo[u] = min(baixo[u], baixo[v]);
    }
    if (baixo[u] == ordem[u]) {  // u fecha um componente
        int v;
        do {
            v = pilha.back();
            pilha.pop_back();
            comp[v] = comps;
        } while (v != u);
        comps++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> q;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }
    fill(comp, comp + N, -1);
    for (int u = 1; u <= n; u++)
        if (ordem[u] == 0) dfs(u);

    // As arestas entre componentes vão do maior número para o menor
    vector<bitset<N>> alcanca(comps);
    for (int u = 1; u <= n; u++)
        for (int v : adj[u])
            if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
    for (int c = 0; c < comps; c++) {
        alcanca[c][c] = 1;
        for (int d : dag[c]) alcanca[c] |= alcanca[d];
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << (alcanca[comp[a]][comp[b]] ? "YES" : "NO") << '\n';
    }
}
