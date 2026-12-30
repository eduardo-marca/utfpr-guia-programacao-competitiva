#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<long long> c(n + 1);
    for (int v = 1; v <= n; v++) cin >> c[v];

    // Ordem de visita a partir da raiz 1: todo pai vem antes dos filhos.
    // Sem recursão, para não estourar a pilha em caminhos longos.
    vector<int> pai(n + 1, 0), ordem = {1};
    for (int i = 0; i < (int)ordem.size(); i++) {
        int v = ordem[i];
        for (int f : adj[v])
            if (f != pai[v]) {
                pai[f] = v;
                ordem.push_back(f);
            }
    }

    // Custo mínimo para pintar as arestas da subárvore de v e, em sobe[v],
    // também a aresta de v para o pai, paga por v.
    vector<long long> fica(n + 1), sobe(n + 1);
    for (int i = n - 1; i >= 0; i--) {
        int v = ordem[i];

        // Começa com todo filho pagando a própria aresta. Passar a aresta
        // do filho f para v economiza sobe[f] - fica[f] >= 0.
        long long base = 0;
        vector<long long> economia;
        for (int f : adj[v])
            if (f != pai[v]) {
                base += sobe[f];
                economia.push_back(sobe[f] - fica[f]);
            }
        sort(economia.rbegin(), economia.rend());

        // v paga as j arestas de maior economia (e talvez a do pai).
        auto custo = [&](long long arestas) {
            return (arestas + k - 1) / k * c[v];
        };
        fica[v] = base;
        sobe[v] = base + custo(1);
        for (int j = 1; j <= (int)economia.size(); j++) {
            base -= economia[j - 1];
            fica[v] = min(fica[v], base + custo(j));
            sobe[v] = min(sobe[v], base + custo(j + 1));
        }
    }

    cout << fica[1] << '\n';
}
