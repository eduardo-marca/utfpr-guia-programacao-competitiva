#include <bits/stdc++.h>
using namespace std;

struct Estrada {
    int destino, cor;
};
struct Chegada {
    int cidade, cor, dist;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<Estrada>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        adj[u].push_back({v, c});
    }

    // Só importam duas chegadas em cada cidade: a primeira e a primeira
    // com uma cor diferente da dela.
    vector<int> chegadas(n + 1, 0), cor1(n + 1, 0);
    queue<Chegada> fila;
    fila.push({1, 0, 0});  // cor 0: nenhuma estrada foi usada ainda
    int resposta = -1;

    while (!fila.empty()) {
        auto [u, cor, dist] = fila.front();
        fila.pop();
        if (u == n) {
            resposta = dist;
            break;
        }
        if (chegadas[u] == 2) continue;
        if (chegadas[u] == 1 && cor == cor1[u]) continue;
        chegadas[u]++;

        if (chegadas[u] == 1) {
            // Primeira chegada: usa todas as estradas de outra cor.
            cor1[u] = cor;
            for (auto [v, c] : adj[u])
                if (c != cor) fila.push({v, c, dist + 1});
        } else {
            // Segunda: só faltavam as estradas da cor da primeira.
            for (auto [v, c] : adj[u])
                if (c == cor1[u]) fila.push({v, c, dist + 1});
        }
    }
    cout << resposta << '\n';
}
