// Contra a DP direta, valor por valor.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-d.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62844);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 12; rep++) {
        int n = al(1, 3000), m = al(1, 8);
        vector<pii> g(m);
        string e = lin(vi{n, m});
        for (auto& [a, b] : g) {
            a = al(1, rep % 2 ? 100 : 5), b = al(0, 4);
            e += lin(vi{a, b});
        }
        vll f(n + 1, 0);
        f[0] = 1;
        for (int x = 1; x <= n; x++)
            for (auto [a, b] : g)
                if (a <= x && x % (1 << b) == 0) f[x] = (f[x] + f[x - a]) % 1000000007;
        assert(roda(e) == to_string(f[n]) + "\n");
    }
}
