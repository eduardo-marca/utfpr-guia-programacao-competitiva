#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> mapa;
const string letra = "UDLR";
const int dl[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
const int INF = 1e9;

// Distância de cada casa até a origem mais próxima.
vector<vector<int>> bfs(const vector<pair<int, int>>& origens) {
    vector<vector<int>> dist(n, vector<int>(m, INF));
    queue<pair<int, int>> fila;
    for (auto [l, c] : origens) {
        dist[l][c] = 0;
        fila.push({l, c});
    }
    while (!fila.empty()) {
        auto [l, c] = fila.front();
        fila.pop();
        for (int d = 0; d < 4; d++) {
            int nl = l + dl[d], nc = c + dc[d];
            if (nl < 0 || nl >= n || nc < 0 || nc >= m) continue;
            if (mapa[nl][nc] == '#' || dist[nl][nc] != INF) continue;
            dist[nl][nc] = dist[l][c] + 1;
            fila.push({nl, nc});
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    mapa.resize(n);
    for (string& linha : mapa) cin >> linha;

    vector<pair<int, int>> monstros, voce;
    for (int l = 0; l < n; l++)
        for (int c = 0; c < m; c++) {
            if (mapa[l][c] == 'M') monstros.push_back({l, c});
            if (mapa[l][c] == 'A') voce.push_back({l, c});
        }
    auto dm = bfs(monstros);
    auto da = bfs(voce);

    for (int l = 0; l < n; l++)
        for (int c = 0; c < m; c++) {
            bool borda = l == 0 || l == n - 1 || c == 0 || c == m - 1;
            if (!borda || da[l][c] >= dm[l][c]) continue;
            // Serve. Volta até A por casas cada vez mais próximas dele.
            string caminho;
            int y = l, x = c;
            while (da[y][x] > 0) {
                for (int d = 0; d < 4; d++) {
                    int ay = y - dl[d], ax = x - dc[d];
                    if (ay < 0 || ay >= n || ax < 0 || ax >= m) continue;
                    if (da[ay][ax] != da[y][x] - 1) continue;
                    caminho += letra[d];
                    y = ay;
                    x = ax;
                    break;
                }
            }
            reverse(caminho.begin(), caminho.end());
            cout << "YES\n" << caminho.size() << '\n' << caminho << '\n';
            return 0;
        }
    cout << "NO\n";
}
