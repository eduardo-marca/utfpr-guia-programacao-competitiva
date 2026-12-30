#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2026 N (Chaves da Nlogônia): cada cabo cria duas chaves, uma para
// cada lado da árvore sem ele. São 2(N - 1) chaves. O(N^2).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    vi pai(n, -1), ordem = {0};
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    vector<vi> chaves(n);
    for (int x = 1; x < n; x++) {                  // cabo entre x e pai[x]
        vector<bool> baixo(n, false);              // na subárvore de x?
        for (int v : ordem)
            baixo[v] = v == x || (v != 0 && baixo[pai[v]]);
        for (int v = 0; v < n; v++)
            chaves[v].push_back(baixo[v] ? 2 * x - 1 : 2 * x);
    }
    cout << 2 * (n - 1) << '\n';
    for (auto& c : chaves) {
        cout << sz(c);
        for (int x : c) cout << ' ' << x;
        cout << '\n';
    }
}
