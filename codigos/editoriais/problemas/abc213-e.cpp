#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int h, w;
    cin >> h >> w;
    vector<string> s(h);
    for (string& linha : s) cin >> linha;
    vector<vector<int>> dist(h, vector<int>(w, INT_MAX));
    deque<tuple<int, int, int>> fila;  // (socos, linha, coluna)
    dist[0][0] = 0;
    fila.push_back({0, 0, 0});
    while (!fila.empty()) {
        auto [d, i, j] = fila.front();
        fila.pop_front();
        if (d > dist[i][j]) continue;  // entrada antiga
        for (int a = -2; a <= 2; a++) {
            for (int b = -2; b <= 2; b++) {
                int x = i + a, y = j + b;
                if (x < 0 || x >= h || y < 0 || y >= w) continue;
                int passos = abs(a) + abs(b);
                if (passos == 1 && s[x][y] == '.' && d < dist[x][y]) {
                    dist[x][y] = d;  // anda de graça
                    fila.push_front({d, x, y});
                }
                // Um soco alcança o quadrado 5 x 5 sem os cantos.
                if (passos < 4 && d + 1 < dist[x][y]) {
                    dist[x][y] = d + 1;
                    fila.push_back({d + 1, x, y});
                }
            }
        }
    }
    cout << dist[h - 1][w - 1] << '\n';
}
