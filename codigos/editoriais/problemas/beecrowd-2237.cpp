#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> ini(8), fim(8);
    for (int& v : ini) cin >> v;
    for (int& v : fim) cin >> v;

    vector<pair<int, int>> vizinhos;
    for (int i = 0; i < 8; i++) {
        if (i % 4 != 3) vizinhos.push_back({i, i + 1});  // mesma linha
        if (i < 4) vizinhos.push_back({i, i + 4});       // mesma coluna
    }

    // Dijkstra: cada vértice é uma arrumação dos 8 containers
    map<vector<int>, int> dist;
    priority_queue<pair<int, vector<int>>, vector<pair<int, vector<int>>>,
                   greater<>> fila;
    dist[ini] = 0;
    fila.push({0, ini});
    while (!fila.empty()) {
        auto [d, v] = fila.top();
        fila.pop();
        if (v == fim) {
            cout << d << '\n';
            break;
        }
        if (d > dist[v]) continue;  // entrada antiga
        for (auto [i, j] : vizinhos) {
            int custo = d + v[i] + v[j];
            swap(v[i], v[j]);
            auto it = dist.find(v);
            if (it == dist.end() || custo < it->second) {
                dist[v] = custo;
                fila.push({custo, v});
            }
            swap(v[i], v[j]);  // desfaz
        }
    }
}
