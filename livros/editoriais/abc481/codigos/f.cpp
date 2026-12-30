#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);  // (destino, dígito)
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    // Cada grupo tem todos os vértices com a mesma pontuação mínima. A fila
    // guarda os grupos em ordem crescente dessa pontuação.
    struct Grupo {
        ll valor;  // pontuação módulo MOD
        vector<int> vertices;
    };
    vector<ll> resposta(n + 1);
    vector<bool> visto(n + 1, false);
    queue<Grupo> fila;
    visto[1] = true;
    fila.push({0, {1}});
    while (!fila.empty()) {
        Grupo g = move(fila.front());
        fila.pop();
        // Separa por dígito as arestas que saem do grupo inteiro.
        array<vector<int>, 10> destinos;
        for (int u : g.vertices)
            for (auto [v, c] : adj[u])
                if (!visto[v]) destinos[c].push_back(v);
        for (int c = 1; c <= 9; c++) {
            Grupo novo{(g.valor * 10 + c) % MOD, {}};
            for (int v : destinos[c]) {
                if (visto[v]) continue;  // já entrou com um dígito menor
                visto[v] = true;
                resposta[v] = novo.valor;
                novo.vertices.push_back(v);
            }
            if (!novo.vertices.empty()) fila.push(move(novo));
        }
    }
    for (int v = 2; v <= n; v++) cout << resposta[v] << '\n';
}
