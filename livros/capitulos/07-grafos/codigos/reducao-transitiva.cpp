// Redução transitiva de um DAG: o menor conjunto de arestas com a mesma
// alcançabilidade (é único). Devolve as arestas que ficam. Com bitset,
// O(n m / 64) de tempo e n * N / 8 bytes. Requer topologica.cpp (kahn).
#include "topologica.cpp"

template <int N>                                 // N >= n
vector<pii> reducao_transitiva(vector<vi> adj) {
    int n = sz(adj);
    vi ordem = kahn(adj), pos(n);
    for (int i = 0; i < n; i++) pos[ordem[i]] = i;
    vector<bitset<N>> alc(n);                    // alc[u]: alcançados por u
    vector<pii> ficam;
    for (int i = n - 1; i >= 0; i--) {           // sucessores já prontos
        int u = ordem[i];
        // do sucessor mais próximo na ordem ao mais distante: se há um
        // caminho mais longo até v, ele começa num sucessor anterior a v
        sort(all(adj[u]), [&](int a, int b) { return pos[a] < pos[b]; });
        for (int v : adj[u]) {
            if (alc[u][v]) continue;             // já alcança: é redundante
            ficam.push_back({u, v});
            alc[u] |= alc[v], alc[u][v] = true;
        }
    }
    return ficam;
}
