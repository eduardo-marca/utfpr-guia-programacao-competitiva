// Contra a soma direta.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-a.cpp"
#undef main

int main() {
    assert(roda("1\n5 3\n2\n1\n1\n") == "COMPRA\nCOMPRA\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 500; rep++) {
        int n = al(1, 8);
        vector<pii> a(n);
        string e = to_string(n) + "\n", r;
        for (auto& [c, v] : a) {
            c = al(0, 4), v = al(c == 0, 4);
            e += to_string(c) + " " + to_string(v) + "\n";
        }
        e += to_string(n) + "\n";
        for (int k = 1; k <= n; k++) {
            int s = 0;
            for (int i = 0; i < k; i++) s += a[i].first - a[i].second;
            e += to_string(k) + "\n";
            r += s > 0 ? "COMPRA\n" : s < 0 ? "VENDA\n" : "NEUTRO\n";
        }
        assert(roda(e) == r);
    }
}
