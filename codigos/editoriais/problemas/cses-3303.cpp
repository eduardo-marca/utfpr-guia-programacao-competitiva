#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<char> temLoja(n + 1, 0);
    queue<array<int, 3>> fila;  // cidade, loja de origem, distância
    for (int i = 0; i < k; i++) {
        int c;
        cin >> c;
        temLoja[c] = 1;
        fila.push({c, c, 0});
    }
    vector<vector<int>> viz(n + 1);
    while (m--) {
        int a, b;
        cin >> a >> b;
        viz[a].push_back(b);
        viz[b].push_back(a);
    }

    // Até duas lojas diferentes por cidade, da mais perto para a mais longe.
    vector<vector<pair<int, int>>> perto(n + 1);  // (loja, distância)
    while (!fila.empty()) {
        auto [v, loja, d] = fila.front();
        fila.pop();
        if (perto[v].size() == 2) continue;
        if (!perto[v].empty() && perto[v][0].first == loja) continue;
        perto[v].push_back({loja, d});
        for (int u : viz[v]) fila.push({u, loja, d + 1});
    }

    for (int v = 1; v <= n; v++) {
        // Em cidade com loja, a primeira da lista é a dela mesma.
        size_t i = temLoja[v] ? 1 : 0;
        cout << (i < perto[v].size() ? perto[v][i].second : -1) << ' ';
    }
    cout << '\n';
}
