#include "carteiro.cpp"
// Força bruta: Dijkstra em (vértice, conjunto de arestas usadas).
ll bruta(int n, const Arestas& ar, bool dir) {
    int m = sz(ar);
    if (!m) return 0;
    int s = get<0>(ar[0]);
    vector<vll> d(n, vll(1 << m, LLONG_MAX));
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>> pq;
    pq.push({0, s, 0}), d[s][0] = 0;
    while (!pq.empty()) {
        auto [c, u, k] = pq.top();
        pq.pop();
        if (c > d[u][k]) continue;
        if (u == s && k == (1 << m) - 1) return c;
        for (int i = 0; i < m; i++) {
            auto [a, b, w] = ar[i];
            for (int l = 0; l < (dir ? 1 : 2); l++, swap(a, b))
                if (a == u && c + w < d[b][k | 1 << i])
                    d[b][k | 1 << i] = c + w, pq.push({c + w, b, k | 1 << i});
        }
    }
    return -1;
}
int main() {
    // figura do texto: quadrado 0-1-2-3 com a diagonal 0-2
    assert(carteiro(4, {{0, 1, 3}, {1, 2, 3}, {2, 3, 4}, {3, 0, 1}, {0, 2, 6}}) == 22);
    // texto: 0->1 (duas vezes) e 1->0: repete 1->0
    assert(carteiro_dirigido(2, {{0, 1, 1}, {0, 1, 1}, {1, 0, 5}}) == 12);
    mt19937 rng(26);
    int sem = 0, com = 0;
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 5 + 1, m = rng() % 8;
        Arestas ar;
        while (m--) ar.push_back({rng() % n, rng() % n, rng() % 6});
        ll a = bruta(n, ar, true), b = bruta(n, ar, false);
        assert(carteiro_dirigido(n, ar) == a);
        assert(carteiro(n, ar) == b);
        (a < 0 ? sem : com)++;
    }
    assert(sem > 300 && com > 300);
}
