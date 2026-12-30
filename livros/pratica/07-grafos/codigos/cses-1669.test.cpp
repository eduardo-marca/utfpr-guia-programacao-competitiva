// Verifica o ciclo impresso; IMPOSSIBLE exatamente quando o grafo é uma
// floresta (m = n - componentes).
#include "scripts/teste_solucao.hpp"
#include "cses-1669.cpp"
#undef main

int main() {
    mt19937 rng(1669);
    for (int t = 0; t < 4000; t++) {
        int n = rng() % 8 + 1;
        set<pii> es;
        int tent = rng() % 10;
        while (tent--) {
            int a = rng() % n, b = rng() % n;
            if (a != b) es.insert({min(a, b), max(a, b)});
        }
        string in = to_string(n) + " " + to_string(sz(es)) + "\n";
        for (auto [a, b] : es) in += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        vi p(n);
        iota(all(p), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        bool tem = false;
        for (auto [a, b] : es) {
            if (f(a) == f(b)) tem = true;
            p[f(a)] = f(b);
        }
        string out = roda(in);
        if (!tem) { assert(out == "IMPOSSIBLE\n"); continue; }
        istringstream is(out);
        int k;
        is >> k;
        vi c(k);
        for (int& x : c) is >> x, x--;
        assert(k >= 4 && c[0] == c[k - 1]);
        assert(sz(set<int>(c.begin(), c.end() - 1)) == k - 1);
        for (int i = 0; i + 1 < k; i++)
            assert(es.count({min(c[i], c[i + 1]), max(c[i], c[i + 1])}));
    }
}
