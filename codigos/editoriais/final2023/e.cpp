#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2023 E (Elevated Profits): junta blocos de cidades. O bloco de menor
// média, fora o da raiz, vem logo depois do bloco do pai. O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, r;
    cin >> n >> r;
    vector<vi> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    vi pai(n + 1, 0), ordem = {r};
    for (int i = 0; i < sz(ordem); i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) pai[v] = ordem[i], ordem.push_back(v);
    // Bloco: soma dos índices e tamanho, guardados na primeira cidade.
    vll soma(n + 1), tam(n + 1, 1);
    iota(all(soma), 0LL);
    vi dono(n + 1);
    iota(all(dono), 0);
    auto acha = [&](int v) {
        while (dono[v] != v) v = dono[v] = dono[dono[v]];
        return v;
    };
    struct Item { ll s, t; int v; };
    auto pior = [](const Item& a, const Item& b) {      // média maior depois
        return a.s * b.t > b.s * a.t;
    };
    priority_queue<Item, vector<Item>, decltype(pior)> pq(pior);
    for (int v = 1; v <= n; v++) if (v != r) pq.push({v, 1, v});
    ll lucro = (ll)n * (n + 1) / 2;       // cada cidade na posição 1
    while (!pq.empty()) {
        auto [s, t, v] = pq.top();
        pq.pop();
        if (dono[v] != v || tam[v] != t) continue;      // item velho
        int p = acha(pai[v]);
        lucro += tam[p] * soma[v];        // o bloco anda tam[p] posições
        soma[p] += soma[v], tam[p] += tam[v], dono[v] = p;
        if (p != r) pq.push({soma[p], tam[p], p});
    }
    cout << lucro << "\n";
}
