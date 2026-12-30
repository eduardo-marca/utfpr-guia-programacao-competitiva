// Compara com a DP por pedra e energia, em casos pequenos.
#include "scripts/teste_solucao.hpp"
#include "sbc2022-k.cpp"
#undef main

int main() {
    mt19937 rng(2022);
    for (int t = 0; t < 60; t++) {
        int n = rng() % 60 + 1, m = rng() % 6 + 1, k = rng() % 401;
        if (t % 2) k %= 20;
        vector<vll> f(n, vll(k + 1, 0));
        vector<pii> s(m);
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        for (auto& [d, p] : s) {
            d = rng() % 10 + 1, p = min(k, (int)(rng() % 6));
            in += to_string(d) + " " + to_string(p) + "\n";
        }
        f[0][0] = 1;
        for (int i = 0; i < n; i++)
            for (int e = 0; e <= k; e++)
                for (auto [d, p] : s)
                    if (i + d < n && e + p <= k)
                        f[i + d][e + p] = (f[i + d][e + p] + f[i][e]) % 1000000000;
        ll r = 0;
        for (ll x : f[n - 1]) r += x;
        assert(roda(in) == to_string(r % 1000000000) + "\n");
    }
    assert(roda("100000 3 10\n1 9\n2 0\n7 3\n") == "85449877\n");
}
