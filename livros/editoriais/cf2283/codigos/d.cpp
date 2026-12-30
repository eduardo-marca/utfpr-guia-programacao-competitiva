#include <bits/stdc++.h>
using namespace std;

// O vértice v está no caminho entre os dois vértices de algum par
// (i, k - i)? Vale quando, sem v, eles caem em componentes diferentes.
bool fica_cinza(const vector<vector<int>>& adj, int v, int k) {
    const int n = (int)adj.size() - 1;
    vector<int> comp(n + 1, 0);  // vizinho de v que leva ao vértice
    comp[v] = -1;
    vector<int> pilha;
    for (int raiz : adj[v]) {
        comp[raiz] = raiz;
        pilha.push_back(raiz);
        while (!pilha.empty()) {
            int u = pilha.back();
            pilha.pop_back();
            for (int w : adj[u]) {
                if (comp[w] != 0) continue;
                comp[w] = raiz;
                pilha.push_back(w);
            }
        }
    }
    for (int i = max(1, k - n); i < k - i; i++)
        if (comp[i] != comp[k - i]) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> adj(n + 1);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int k = n + 1;  // com n par, pinta todos de preto
        if (n % 2 == 1) {
            // Cada candidato deixa exatamente um vértice sem par.
            if (fica_cinza(adj, n, n)) k = n;
            else if (fica_cinza(adj, 1, n + 2)) k = n + 2;
            // Senão, n + 1 serve: ou o vértice do meio fica cinza, ou
            // nenhum dos três candidatos consegue um cinza.
        }
        cout << k << '\n';
    }
}
