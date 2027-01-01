#include <bits/stdc++.h>
using namespace std;

struct Aresta {
    int para, cap;
    long long custo;
};
vector<Aresta> arestas;  // a aresta e e a volta dela são e e e ^ 1
vector<vector<int>> saem;

void liga(int a, int b, int cap, long long custo) {
    saem[a].push_back(arestas.size());
    arestas.push_back({b, cap, custo});
    saem[b].push_back(arestas.size());
    arestas.push_back({a, 0, -custo});
}

// Caminho mais barato de s a t (Bellman-Ford com fila). Guarda em veio[v]
// a aresta que chega a v e devolve o custo, ou INF se não há caminho.
const long long INF = 1e18;
long long maisBarato(int s, int t, vector<int>& veio) {
    int n = saem.size();
    vector<long long> dist(n, INF);
    vector<char> naFila(n, 0);
    queue<int> fila;
    dist[s] = 0;
    fila.push(s);
    while (!fila.empty()) {
        int v = fila.front();
        fila.pop();
        naFila[v] = 0;
        for (int e : saem[v]) {
            auto [u, cap, custo] = arestas[e];
            if (cap == 0 || dist[v] + custo >= dist[u]) continue;
            dist[u] = dist[v] + custo;
            veio[u] = e;
            if (!naFila[u]) {
                naFila[u] = 1;
                fila.push(u);
            }
        }
    }
    return dist[t];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    saem.resize(n + 1);
    while (m--) {
        int a, b, r, c;
        cin >> a >> b >> r >> c;
        liga(a, b, r, c);
    }

    long long total = 0;
    vector<int> veio(n + 1);
    while (k > 0) {
        long long custo = maisBarato(1, n, veio);
        if (custo == INF) break;
        int passa = k;  // quantas encomendas cabem neste caminho
        for (int v = n; v != 1; v = arestas[veio[v] ^ 1].para)
            passa = min(passa, arestas[veio[v]].cap);
        for (int v = n; v != 1; v = arestas[veio[v] ^ 1].para) {
            arestas[veio[v]].cap -= passa;
            arestas[veio[v] ^ 1].cap += passa;
        }
        k -= passa;
        total += passa * custo;
    }
    cout << (k == 0 ? total : -1) << '\n';
}
