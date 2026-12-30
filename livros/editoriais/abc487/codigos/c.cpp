#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(n));
    for (auto& linha : a)
        for (int& x : linha) cin >> x;

    // dist[i][j]: quantas células ele come até (i, j), contando as duas
    // pontas; -1 se ainda não foi alcançada.
    vector<vector<int>> dist(n, vector<int>(n, -1));
    queue<pair<int, int>> fila;
    dist[0][0] = 1;
    fila.push({0, 0});

    const int di[] = {1, -1, 0, 0}, dj[] = {0, 0, 1, -1};
    while (!fila.empty()) {
        auto [i, j] = fila.front();
        fila.pop();
        for (int d = 0; d < 4; d++) {
            int x = i + di[d], y = j + dj[d];
            if (x < 0 || x >= n || y < 0 || y >= n) continue;
            if (dist[x][y] != -1) continue;
            // Com i + j par (índices a partir de 0), esta é uma célula de
            // ordem ímpar, e a próxima tem que ser menor. Senão, maior.
            bool pode = (i + j) % 2 == 0 ? a[x][y] < a[i][j]
                                         : a[x][y] > a[i][j];
            if (!pode) continue;
            dist[x][y] = dist[i][j] + 1;
            fila.push({x, y});
        }
    }

    cout << dist[n - 1][n - 1] << '\n';
}
