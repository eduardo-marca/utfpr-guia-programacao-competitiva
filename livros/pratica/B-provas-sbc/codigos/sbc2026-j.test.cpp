// Contra Bellman-Ford com todas as arestas.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-j.cpp"
#undef main

int main() {
    assert(roda("8 4 3 7\n1 4 7 10 -2\n6 5 8 0 1\n4 1 2 3 0\n3 1 5 4 6\n") ==
           "-1\n");
    assert(roda("6 3 5 2\n1 2 6 2 3\n3 5 6 1 0\n6 5 5 1 1\n") == "8\n");
    assert(roda("1 1 1 1\n1 1 1 0 0\n") == "0\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    int sim = 0;
    for (int rep = 0; rep < 4000; rep++) {
        int n = al(1, 12), m = al(1, 14), a = al(1, n), b = al(1, n);
        ll esc = rep % 2 ? 1 : 20000000;           // custos grandes também
        string e;
        for (int x : {n, m, a, b}) e += to_string(x) + " ";
        e += "\n";
        struct Ar { int u, v; ll c; };
        vector<Ar> ar;
        for (int i = 0; i < m; i++) {
            int u = al(1, n), l = al(1, n), r = al(1, n);
            if (l > r) swap(l, r);
            ll k = al(-5, 5) * esc, x = al(0, 9) * esc + al(0, 3);
            if (x + (r - l) * k < 0) x -= (r - l) * k;
            for (ll y : {(ll)u, (ll)l, (ll)r, x, k}) e += to_string(y) + " ";
            e += "\n";
            for (int v = l; v <= r; v++) ar.push_back({u, v, x + (v - l) * k});
        }
        vll d(n + 1, 4e18);
        d[1] = 0;
        for (int i = 0; i < n; i++)
            for (auto& [u, v, c] : ar)
                if (d[u] < 4e18) d[v] = min(d[v], d[u] + c);
        ll r = max(d[a], d[b]) == (ll)4e18 ? -1 : d[a] + d[b];
        sim += r > 0;
        assert(roda(e) == to_string(r) + "\n");
    }
    assert(sim > 1000);
}
