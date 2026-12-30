// Contra todos os subconjuntos de dispositivos.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-h.cpp"
#undef main

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    int sim = 0;
    for (int rep = 0; rep < 3000; rep++) {
        int n = al(1, 7), m = al(1, 7), v = 0;
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (int i = 0; i < n; i++) {
            int b = al(0, 1);
            v |= b << i;
            e += to_string(b) + " ";
        }
        e += "\n";
        set<int> alc = {0};                        // máscaras alcançáveis
        while (m--) {
            int l = al(1, n), r = al(1, n), mask = 0;
            if (l > r) swap(l, r);
            e += to_string(l) + " " + to_string(r) + "\n";
            for (int i = l; i <= r; i++) mask |= 1 << (i - 1);
            set<int> novo = alc;
            for (int x : alc) novo.insert(x ^ mask);
            alc = novo;
        }
        sim += alc.count(v);
        assert(roda(e) == (alc.count(v) ? "YES\n" : "NO\n"));
    }
    assert(sim > 300 && sim < 2700);
}
