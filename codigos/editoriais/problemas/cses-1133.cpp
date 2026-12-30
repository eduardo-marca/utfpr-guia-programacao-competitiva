#include <bits/stdc++.h>
using namespace std;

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

    // Ordem de uma BFS a partir de 1: cada pai vem antes dos filhos.
    vector<int> pai(n + 1, 0), nivel(n + 1, 0), ordem = {1};
    for (int i = 0; i < n; i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) {
                pai[v] = ordem[i];
                nivel[v] = nivel[ordem[i]] + 1;
                ordem.push_back(v);
            }

    vector<int> tam(n + 1, 1);
    for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];

    vector<long long> soma(n + 1, 0);
    for (int v = 1; v <= n; v++) soma[1] += nivel[v];
    // Do pai para v: tam[v] vértices ficam mais perto, e os outros, mais
    // longe.
    for (int i = 1; i < n; i++) {
        int v = ordem[i];
        soma[v] = soma[pai[v]] - tam[v] + (n - tam[v]);
    }
    for (int v = 1; v <= n; v++) cout << soma[v] << ' ';
    cout << '\n';
}
