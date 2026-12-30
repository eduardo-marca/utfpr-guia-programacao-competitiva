#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// Final 2024 B (Biketopia's Cyclic Track): ciclo cuja remoção não desconecta
// o grafo (grau mínimo 3). Aresta de retorno cujo ancestral é o mais
// fundo, mais o caminho da árvore. DFS iterativa, O(N + M).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pii>> adj(n);                    // (vizinho, estrada)
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back({v, i}), adj[v].push_back({u, i});
    }
    vi prof(n, -1), pai(n, -1), ar_pai(n, 0), it(n, 0), pilha = {0};
    prof[0] = 0;
    int topo = -1, fundo = -1, volta = 0;          // melhor retorno
    while (!pilha.empty()) {
        int v = pilha.back();
        if (it[v] == sz(adj[v])) {
            pilha.pop_back();
            continue;
        }
        auto [u, id] = adj[v][it[v]++];
        if (prof[u] == -1) {
            prof[u] = prof[v] + 1, pai[u] = v, ar_pai[u] = id;
            pilha.push_back(u);
        } else if (id != ar_pai[v] && prof[u] < prof[v]) {
            if (topo == -1 || prof[u] > prof[topo])
                topo = u, fundo = v, volta = id;
        }
    }
    vi ciclo = {volta};
    for (int v = fundo; v != topo; v = pai[v]) ciclo.push_back(ar_pai[v]);
    cout << sz(ciclo) << '\n';
    for (int e : ciclo) cout << e << ' ';
    cout << '\n';
}
