#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2026 L (Lookout Towers): DP na árvore. Para cada vértice, a torre
// mais próxima na subárvore e quantas empatam; os pares se formam ao juntar
// os filhos. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    const int INF = 1e9;
    vi dist(n, INF), pai(n, -1);
    vll qtd(n, 0);
    for (int i = 0; i < n; i++) {
        int w;
        cin >> w;
        if (w) dist[i] = 0, qtd[i] = 1;
    }
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    vi ordem = {0};
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    ll melhor = INF, pares = 0;
    for (int i = n - 1; i > 0; i--) {     // filhos antes dos pais
        int v = ordem[i], p = pai[v];
        if (dist[v] == INF) continue;
        int d = dist[v] + 1;
        ll soma = (ll)dist[p] + d;
        if (soma < melhor) melhor = soma, pares = 0;
        if (soma == melhor) pares += qtd[p] * qtd[v];
        if (d < dist[p]) dist[p] = d, qtd[p] = 0;
        if (d == dist[p]) qtd[p] += qtd[v];
    }
    cout << melhor << " " << pares << "\n";
}
