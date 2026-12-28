#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> votos(n + 1);          // votos[c]: primeiras opções de c
    vector<vector<int>> segunda(n + 1);  // segundas opções de quem vota em c
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        votos[a]++;
        segunda[a].push_back(b);
    }

    // x ganha de y: mais votos ou, no empate, número menor. O candidato 0
    // significa "ninguém" e perde de todos.
    auto ganha = [&](int x, int y) {
        if (x == 0 || y == 0) return y == 0;
        return votos[x] != votos[y] ? votos[x] > votos[y] : x < y;
    };

    // Os dois melhores quando ninguém desiste.
    int p1 = 0, p2 = 0;
    for (int c = 1; c <= n; c++) {
        if (ganha(c, p1)) p2 = p1, p1 = c;
        else if (ganha(c, p2)) p2 = c;
    }

    for (int k = 1; k <= n; k++) {
        for (int b : segunda[k]) votos[b]++;  // transfere os votos de k
        // Vence o melhor de antes (sem k) ou alguém que recebeu votos.
        int melhor = k == p1 ? p2 : p1;
        for (int b : segunda[k])
            if (ganha(b, melhor)) melhor = b;
        cout << melhor << '\n';
        for (int b : segunda[k]) votos[b]--;  // desfaz
    }
}
