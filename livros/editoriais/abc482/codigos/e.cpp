#include <bits/stdc++.h>
using namespace std;

struct Busca {
    vector<int> dist, pai, ordem;  // ordem: do mais perto ao mais longe
};

Busca bfs(const vector<vector<int>>& g, int s) {
    Busca b{vector<int>(g.size(), -1), vector<int>(g.size(), -1), {s}};
    b.dist[s] = 0;
    for (size_t i = 0; i < b.ordem.size(); i++) {
        int v = b.ordem[i];
        for (int w : g[v])
            if (b.dist[w] == -1) {
                b.dist[w] = b.dist[v] + 1;
                b.pai[w] = v;
                b.ordem.push_back(w);
            }
    }
    return b;
}

// Quantos pares de posições têm valores iguais.
template <class T>
long long pares_iguais(vector<T> v) {
    sort(v.begin(), v.end());
    long long total = 0, iguais = 0;
    for (size_t i = 0; i < v.size(); i++) {
        iguais = i > 0 && v[i] == v[i - 1] ? iguais + 1 : 0;
        total += iguais;  // pares de i com os iguais anteriores
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Cada aresta ganha um vértice no meio (n, n + 1, ..., 2n - 2). O
    // diâmetro dobra e fica par: o centro é sempre um vértice.
    vector<vector<int>> g(2 * n - 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        for (int x : {u - 1, v - 1}) {
            g[x].push_back(n + i);
            g[n + i].push_back(x);
        }
    }
    vector<int> cor(n);
    for (int& c : cor) cin >> c;

    // Duas BFS acham um diâmetro; o centro é o meio do caminho.
    int a = bfs(g, 0).ordem.back();
    Busca de_a = bfs(g, a);
    int centro = de_a.ordem.back();
    int raio = de_a.dist[centro] / 2;
    for (int i = 0; i < raio; i++) centro = de_a.pai[centro];

    // ramo[v]: vizinho do centro por onde passa o caminho até v.
    Busca b = bfs(g, centro);
    vector<int> ramo(g.size()), cores;
    vector<pair<int, int>> cores_ramos;
    for (int v : b.ordem) {
        if (v == centro) continue;
        ramo[v] = b.pai[v] == centro ? v : ramo[b.pai[v]];
        if (b.dist[v] == raio) {  // v é ponta de algum diâmetro
            cores.push_back(cor[v]);
            cores_ramos.push_back({cor[v], ramo[v]});
        }
    }
    // Mesma cor, menos os que também estão no mesmo ramo.
    cout << pares_iguais(cores) - pares_iguais(cores_ramos) << '\n';
}
