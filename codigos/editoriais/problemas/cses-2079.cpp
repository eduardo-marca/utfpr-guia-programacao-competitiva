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
    vector<int> pai(n + 1, 0), ordem = {1};
    for (int i = 0; i < n; i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) {
                pai[v] = ordem[i];
                ordem.push_back(v);
            }
    vector<int> tam(n + 1, 1);
    for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];

    // Desce enquanto algum filho tiver mais da metade dos vértices.
    int c = 1;
    bool desceu = true;
    while (desceu) {
        desceu = false;
        for (int v : adj[c])
            if (v != pai[c] && tam[v] > n / 2) {
                c = v;
                desceu = true;
                break;
            }
    }
    cout << c << '\n';
}
