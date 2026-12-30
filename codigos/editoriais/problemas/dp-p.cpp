#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 1'000'000'007;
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

    // Maneiras de pintar a subárvore de v, conforme a cor de v
    vector<long long> branco(n + 1, 1), preto(n + 1, 1);
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i], p = pai[v];
        branco[p] = branco[p] * (branco[v] + preto[v]) % MOD;
        preto[p] = preto[p] * branco[v] % MOD;
    }
    cout << (branco[1] + preto[1]) % MOD << '\n';
}
