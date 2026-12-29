#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> mapa(n);
    for (string& linha : mapa) cin >> linha;

    const int dl[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    int salas = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (mapa[i][j] != '.') continue;
            salas++;  // piso ainda não visitado: sala nova
            queue<pair<int, int>> fila;
            fila.push({i, j});
            mapa[i][j] = '#';  // visitada: vira parede
            while (!fila.empty()) {
                auto [l, c] = fila.front();
                fila.pop();
                for (int d = 0; d < 4; d++) {
                    int nl = l + dl[d], nc = c + dc[d];
                    if (nl < 0 || nl >= n || nc < 0 || nc >= m) continue;
                    if (mapa[nl][nc] != '.') continue;
                    mapa[nl][nc] = '#';
                    fila.push({nl, nc});
                }
            }
        }
    cout << salas << '\n';
}
