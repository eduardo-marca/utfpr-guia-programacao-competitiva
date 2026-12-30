// Contra todos os clientes, em cada consulta.
#include "scripts/teste_solucao.hpp"
#include "final2023-a.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 2000; rep++) {
        int n = rng() % 8 + 1, q = 25, m = rep % 2 ? 12 : 1000000000;
        set<int> a, b;
        while (sz(a) < n) a.insert(rng() % m + 1);
        while (sz(b) < n) b.insert(rng() % m + 1);
        vll s(all(a)), p(b.rbegin(), b.rend());
        string e = to_string(n) + "\n", r;
        for (int i = 0; i < n; i++)
            e += to_string(s[i]) + " " + to_string(p[i]) + "\n";
        e += to_string(q) + "\n";
        vector<pll> c;
        while (q--) {
            if (rng() % 2) {
                c.push_back({rng() % m + 1, rng() % m + 1});
                e += "c " + to_string(c.back().first) + " " +
                     to_string(c.back().second) + "\n";
            } else {
                int i = rng() % n;
                ll x = 0;
                for (auto [f, g] : c)
                    if (f >= s[i]) x = max(x, (g - p[i]) * (f - s[i] + 1));
                e += "s " + to_string(i + 1) + "\n";
                r += to_string(x) + "\n";
            }
        }
        assert(roda(e) == r);
    }
}
