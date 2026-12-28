#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int h, w, k;
    cin >> h >> w >> k;
    vector<string> s(h);
    for (auto& linha : s) cin >> linha;

    // Linhas e colunas que têm alguma bomba.
    vector<bool> bomba_lin(h, false), bomba_col(w, false);
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            if (s[i][j] == '#') bomba_lin[i] = bomba_col[j] = true;

    // BFS com várias origens: todas as células seguras têm distância 0.
    vector<vector<int>> dist(h, vector<int>(w, -1));  // -1: não visitada
    queue<pair<int, int>> fila;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            if (!bomba_lin[i] && !bomba_col[j]) {
                dist[i][j] = 0;
                fila.push({i, j});
            }

    const int di[] = {-1, 1, 0, 0}, dj[] = {0, 0, -1, 1};
    int resposta = 0;
    while (!fila.empty()) {
        auto [i, j] = fila.front();
        fila.pop();
        resposta++;                    // só entra na fila quem está a <= k
        if (dist[i][j] == k) continue;  // os vizinhos ficariam longe demais
        for (int d = 0; d < 4; d++) {
            int a = i + di[d], b = j + dj[d];
            if (a < 0 || a >= h || b < 0 || b >= w) continue;
            if (s[a][b] == '#' || dist[a][b] != -1) continue;
            dist[a][b] = dist[i][j] + 1;
            fila.push({a, b});
        }
    }
    cout << resposta << '\n';
}
