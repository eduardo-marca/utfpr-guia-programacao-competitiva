// Contra a DP por número de arestas do caminho.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-m.cpp"
#undef main

int main() {
    assert(roda("3 3 0\n1 2 5 2\n2 3 7 1\n1 3 20 3\n") == "12\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        int n = al(2, 7), k = al(0, 3), m = 0;
        string e;
        struct Ar { int u, v; ll f, w; };
        vector<Ar> ar;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) {
                if (j != i + 1 && al(0, 1)) continue;
                int f = al(1, 20), w = al(0, 2) ? al(1, 20) : -1;
                m++;
                for (int x : {i, j, f, w}) e += to_string(x) + " ";
                e += "\n";
                ar.push_back({i, j, f, w}), ar.push_back({j, i, f, w});
            }
        e = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n" + e;
        const ll INF = 1e18;
        vector<vll> d(n + 1, vll(k + 1, INF));
        d[1][0] = 0;
        for (int i = 0; i < n * (k + 1); i++)
            for (auto& [u, v, f, w] : ar)
                for (int j = 0; j <= k; j++) {
                    d[v][j] = min(d[v][j], d[u][j] + f);
                    if (j && w != -1) d[v][j] = min(d[v][j], d[u][j - 1] + w);
                }
        ll r = *min_element(all(d[n]));
        assert(roda(e) == to_string(r) + "\n");
    }
}
