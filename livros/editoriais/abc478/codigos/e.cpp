#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<array<int, 3>> cond(q);
    vector<vector<int>> adj(n + 1), rev(n + 1);  // grafo e transposto
    for (auto& [t, u, v] : cond) {
        cin >> t >> u >> v;
        adj[u].push_back(v);
        rev[v].push_back(u);
    }

    // Kosaraju, sem recursão. 1a busca: ordem de término dos vértices.
    vector<int> ordem, pilha, prox(n + 1, 0);
    vector<bool> visto(n + 1, false);
    for (int s = 1; s <= n; s++) {
        if (visto[s]) continue;
        visto[s] = true;
        pilha.push_back(s);
        while (!pilha.empty()) {
            int u = pilha.back();
            if (prox[u] < (int)adj[u].size()) {
                int v = adj[u][prox[u]++];
                if (!visto[v]) {
                    visto[v] = true;
                    pilha.push_back(v);
                }
            } else {  // u terminou
                ordem.push_back(u);
                pilha.pop_back();
            }
        }
    }

    // 2a busca: no transposto, do último a terminar para o primeiro. As
    // componentes saem numeradas em ordem topológica, a partir de 1.
    vector<int> comp(n + 1, 0);
    int total = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (comp[ordem[i]]) continue;
        comp[ordem[i]] = ++total;
        pilha.push_back(ordem[i]);
        while (!pilha.empty()) {
            int u = pilha.back();
            pilha.pop_back();
            for (int v : rev[u])
                if (!comp[v]) {
                    comp[v] = total;
                    pilha.push_back(v);
                }
        }
    }

    // Um "<" entre vértices da mesma componente é impossível.
    bool ok = true;
    for (auto [t, u, v] : cond)
        if (t == 1 && comp[u] == comp[v]) ok = false;

    if (!ok) {
        cout << "No\n";
    } else {
        cout << "Yes\n";
        for (int i = 1; i <= n; i++) cout << comp[i] << (i < n ? ' ' : '\n');
    }
}
