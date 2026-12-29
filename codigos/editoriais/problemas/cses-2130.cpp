#include <bits/stdc++.h>
using namespace std;

struct Aresta {
    int para, cap, custo;
};
vector<Aresta> arestas;  // a volta da aresta i é a aresta i ^ 1
vector<vector<int>> adj;

void liga(int a, int b) {
    adj[a].push_back(arestas.size());
    arestas.push_back({b, 1, 1});   // cada teleporte: uma vez, uma moeda
    adj[b].push_back(arestas.size());
    arestas.push_back({a, 0, -1});  // desfazer o uso devolve a moeda
}

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    adj.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        liga(a, b);
    }

    const int INF = 1e9;
    int total = 0;
    for (int dia = 0; dia < k; dia++) {
        // Bellman-Ford com fila: há custos negativos nas arestas de volta.
        vector<int> dist(n + 1, INF), veio(n + 1, -1);
        vector<bool> na_fila(n + 1, false);
        queue<int> fila;
        dist[1] = 0;
        fila.push(1);
        while (!fila.empty()) {
            int v = fila.front();
            fila.pop();
            na_fila[v] = false;
            for (int id : adj[v]) {
                auto [u, cap, custo] = arestas[id];
                if (cap == 0 || dist[v] + custo >= dist[u]) continue;
                dist[u] = dist[v] + custo;
                veio[u] = id;
                if (!na_fila[u]) {
                    na_fila[u] = true;
                    fila.push(u);
                }
            }
        }
        if (dist[n] == INF) {
            cout << -1 << '\n';
            return 0;
        }
        total += dist[n];
        for (int v = n; v != 1; v = arestas[veio[v] ^ 1].para) {
            arestas[veio[v]].cap--;
            arestas[veio[v] ^ 1].cap++;
        }
    }

    cout << total << '\n';
    // Cada dia segue teleportes usados, gastando cada um.
    for (int dia = 0; dia < k; dia++) {
        vector<int> rota = {1};
        while (rota.back() != n) {
            for (int id : adj[rota.back()]) {
                // Índice par é teleporte de verdade; cap 0 diz que foi usado.
                if (id % 2 == 0 && arestas[id].cap == 0) {
                    arestas[id].cap = 1;
                    rota.push_back(arestas[id].para);
                    break;
                }
            }
        }
        cout << rota.size() << '\n';
        for (int v : rota) cout << v << ' ';
        cout << '\n';
    }
}
