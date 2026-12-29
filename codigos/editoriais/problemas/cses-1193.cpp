#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> mapa(n);
    for (string& linha : mapa) cin >> linha;

    const string letra = "UDLR";
    const int dl[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    // passo[l][c]: direção usada para chegar à casa; -1 = não visitada
    vector<vector<int>> passo(n, vector<int>(m, -1));
    queue<pair<int, int>> fila;
    pair<int, int> inicio, fim;
    for (int l = 0; l < n; l++)
        for (int c = 0; c < m; c++) {
            if (mapa[l][c] == 'A') inicio = {l, c};
            if (mapa[l][c] == 'B') fim = {l, c};
        }

    fila.push(inicio);
    passo[inicio.first][inicio.second] = 0;  // só para marcar
    while (!fila.empty()) {
        auto [l, c] = fila.front();
        fila.pop();
        for (int d = 0; d < 4; d++) {
            int nl = l + dl[d], nc = c + dc[d];
            if (nl < 0 || nl >= n || nc < 0 || nc >= m) continue;
            if (mapa[nl][nc] == '#' || passo[nl][nc] != -1) continue;
            passo[nl][nc] = d;
            fila.push({nl, nc});
        }
    }

    if (passo[fim.first][fim.second] == -1) {
        cout << "NO\n";
        return 0;
    }
    // Volta do fim ao início, desfazendo cada passo.
    string caminho;
    auto [l, c] = fim;
    while (make_pair(l, c) != inicio) {
        int d = passo[l][c];
        caminho += letra[d];
        l -= dl[d];
        c -= dc[d];
    }
    reverse(caminho.begin(), caminho.end());
    cout << "YES\n" << caminho.size() << '\n' << caminho << '\n';
}
