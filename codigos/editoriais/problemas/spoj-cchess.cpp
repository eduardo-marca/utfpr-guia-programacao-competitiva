#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int DX[] = {1, 1, 2, 2, -1, -1, -2, -2};
const int DY[] = {2, -2, 1, -1, 2, -2, 1, -1};

// Menor custo da casa inicial até todas as outras. Casa (x, y) = 8x + y.
vector<int> dijkstra(int inicio) {
    vector<int> dist(64, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> fila;
    dist[inicio] = 0;
    fila.push({0, inicio});
    while (!fila.empty()) {
        auto [d, casa] = fila.top();
        fila.pop();
        if (d > dist[casa]) continue;  // entrada antiga
        int x = casa / 8, y = casa % 8;
        for (int i = 0; i < 8; i++) {
            int nx = x + DX[i], ny = y + DY[i];
            if (nx < 0 || nx > 7 || ny < 0 || ny > 7) continue;
            int novo = d + x * nx + y * ny;
            if (novo < dist[8 * nx + ny]) {
                dist[8 * nx + ny] = novo;
                fila.push({novo, 8 * nx + ny});
            }
        }
    }
    return dist;
}

int main() {
    int a, b, c, d;
    while (cin >> a >> b >> c >> d) {
        int resp = dijkstra(8 * a + b)[8 * c + d];
        cout << (resp == INF ? -1 : resp) << '\n';
    }
}
