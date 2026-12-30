#include <bits/stdc++.h>
using namespace std;

struct Aresta {
    int u, v;
    long long c;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<Aresta> e(m);
        for (auto& [u, v, c] : e) {
            cin >> u >> v >> c;
            u--, v--;
        }
        sort(e.begin(), e.end(),
             [](const Aresta& a, const Aresta& b) { return a.c < b.c; });

        // melhor[v]: maior soma de um passeio crescente que termina em v,
        // só com as arestas já processadas.
        vector<long long> melhor(n, 0);
        for (int i = 0; i < m;) {
            int j = i;  // [i, j): arestas de mesmo peso
            while (j < m && e[j].c == e[i].c) j++;

            // 1) Calcula tudo com os valores de antes do grupo.
            vector<pair<int, long long>> novos;  // (vértice, soma)
            for (int k = i; k < j; k++) {
                auto [u, v, c] = e[k];
                novos.push_back({v, melhor[u] + c});
                novos.push_back({u, melhor[v] + c});
            }
            // 2) Só depois atualiza.
            for (auto [v, soma] : novos) melhor[v] = max(melhor[v], soma);
            i = j;
        }
        cout << *max_element(melhor.begin(), melhor.end()) << '\n';
    }
}
