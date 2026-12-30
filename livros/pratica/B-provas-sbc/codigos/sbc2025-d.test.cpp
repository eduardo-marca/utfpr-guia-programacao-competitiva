// Contra a busca de uma ordem para cada subconjunto.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-d.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

bool joga(const vector<pii>& p, int falta, int a, int b) {
    if (!falta) return true;
    for (int i = 0; i < sz(p); i++) {
        if (!(falta >> i & 1)) continue;
        auto [x, y] = p[i];
        for (int l = 0; l < 2; l++, swap(x, y)) {
            if (a == 0 && joga(p, falta ^ 1 << i, x, y)) return true;
            if (a && x == a && joga(p, falta ^ 1 << i, y, b)) return true;
            if (a && x == b && joga(p, falta ^ 1 << i, a, y)) return true;
        }
    }
    return false;
}

int main() {
    mt19937 rng(62875);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1; rep++) {
        string e = "60\n", r;
        for (int t = 0; t < 60; t++) {
            int n = al(1, 7);
            set<pii> s;
            while (sz(s) < n) {
                int a = al(1, 4), b = al(a, 4);
                s.insert({a, b});
            }
            vector<pii> p(all(s));
            e += to_string(n) + "\n";
            for (auto [a, b] : p) e += lin(vi{a, b});
            int c = 0;
            for (int m = 1; m < 1 << n; m++) c += joga(p, m, 0, 0);
            r += to_string(c) + "\n";
        }
        assert(roda(e) == r);
    }
}
