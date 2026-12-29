#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, l;
    cin >> h >> l;
    vector<vector<int>> cor(h, vector<int>(l));
    for (auto& linha : cor)
        for (int& c : linha) cin >> c;

    // Os buracos recebem uma cor nova: o 0 já serve como essa cor
    vector<vector<bool>> visto(h, vector<bool>(l, false));
    int menor = h * l;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < l; j++) {
            if (visto[i][j]) continue;
            int area = 0;
            queue<pair<int, int>> fila;
            fila.push({i, j});
            visto[i][j] = true;
            while (!fila.empty()) {
                auto [a, b] = fila.front();
                fila.pop();
                area++;
                const int da[] = {1, -1, 0, 0}, db[] = {0, 0, 1, -1};
                for (int d = 0; d < 4; d++) {
                    int x = a + da[d], y = b + db[d];
                    if (x < 0 || x >= h || y < 0 || y >= l) continue;
                    if (visto[x][y] || cor[x][y] != cor[a][b]) continue;
                    visto[x][y] = true;
                    fila.push({x, y});
                }
            }
            menor = min(menor, area);
        }
    cout << menor << '\n';
}
