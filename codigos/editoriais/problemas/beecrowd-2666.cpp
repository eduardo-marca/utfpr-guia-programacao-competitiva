#include <bits/stdc++.h>
using namespace std;

int carga;
vector<vector<pair<int, int>>> adj;  // (vizinha, comprimento)
vector<int> ouro;
long long distancia = 0;

// Devolve o ouro devido por toda a subárvore de v.
int coleta(int v, int pai) {
    int total = ouro[v];
    for (auto [u, comprimento] : adj[v]) {
        if (u == pai) continue;
        int abaixo = coleta(u, v);
        int viagens = (abaixo + carga - 1) / carga;  // divisão para cima
        distancia += 2LL * viagens * comprimento;    // ida e volta
        total += abaixo;
    }
    return total;
}

int main() {
    int n;
    cin >> n >> carga;
    adj.resize(n + 1);
    ouro.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> ouro[i];
    for (int i = 1; i < n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    coleta(1, 0);
    cout << distancia << '\n';
}
