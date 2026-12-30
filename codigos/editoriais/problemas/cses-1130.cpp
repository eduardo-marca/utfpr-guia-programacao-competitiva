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
    for (int i = 0; i < (int)ordem.size(); i++) {
        int u = ordem[i];
        for (int v : adj[u])
            if (v != pai[u]) {
                pai[v] = u;
                ordem.push_back(v);
            }
    }

    // De baixo para cima: junta o vértice com o pai se os dois estão livres.
    vector<bool> usado(n + 1, false);
    int pares = 0;
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i];
        if (!usado[v] && !usado[pai[v]]) {
            usado[v] = usado[pai[v]] = true;
            pares++;
        }
    }
    cout << pares << '\n';
}
