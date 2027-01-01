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

    int n, k;
    cin >> n >> k;
    // Linhas: 0 a n - 1. Colunas: n a 2n - 1. Origem: 2n. Destino: 2n + 1.
    int s = 2 * n, t = 2 * n + 1;
    saem.resize(2 * n + 2);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long a;
            cin >> a;
            liga(i, n + j, 1, -a);  // custo negativo: queremos o maior
        }
    for (int i = 0; i < n; i++) {
        liga(s, i, k, 0);
        liga(n + i, t, k, 0);
    }

    long long total = 0;
    vector<int> veio(2 * n + 2);
    while (true) {
        long long custo = maisBarato(s, t, veio);
        if (custo >= 0) break;  // não há caminho ou ele não aumenta a soma
        total -= custo;
        for (int v = t; v != s; v = arestas[veio[v] ^ 1].para) {
            arestas[veio[v]].cap--;
            arestas[veio[v] ^ 1].cap++;
        }
    }

    cout << total << '\n';
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // A casa (i, j) foi a aresta de número i * n + j.
            bool usada = arestas[2 * (i * n + j)].cap == 0;
            cout << (usada ? 'X' : '.');
        }
        cout << '\n';
    }
}
