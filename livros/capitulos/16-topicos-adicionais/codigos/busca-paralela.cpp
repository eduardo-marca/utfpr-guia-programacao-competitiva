#include "../../05-estruturas-de-dados/codigos/dsu.cpp"
// Busca binária paralela. Exemplo: as arestas e[0..m-1] de um grafo com
// n vértices chegam em ordem; para cada consulta (u, v), qual o menor k
// tal que u e v ficam conectados usando só as k primeiras arestas?
// (0 se u = v; -1 se nunca.) Todas as buscas andam juntas: a cada
// rodada, as consultas são ordenadas pelo meio do seu intervalo e uma
// única passada pelas arestas, com DSU, testa todas.
// O((m + q) log m) operações de DSU, mais as ordenações.
vi busca_paralela(int n, const vector<pii>& e, const vector<pii>& q) {
    int m = sz(e), Q = sz(q);
    vi lo(Q, 0), hi(Q, m + 1);            // resposta em [lo, hi]; m+1: nunca
    while (true) {
        vector<pii> meio;                 // {meio, consulta} ainda abertas
        for (int i = 0; i < Q; i++)
            if (lo[i] < hi[i]) meio.push_back({(lo[i] + hi[i]) / 2, i});
        if (meio.empty()) break;
        sort(all(meio));
        DSU d(n);
        int k = 0;                        // arestas já acrescentadas
        for (auto [md, i] : meio) {
            while (k < md) d.unir(e[k].first, e[k].second), k++;
            if (d.mesmo(q[i].first, q[i].second)) hi[i] = md;
            else lo[i] = md + 1;
        }
    }
    for (int& x : lo) if (x == m + 1) x = -1;
    return lo;
}
