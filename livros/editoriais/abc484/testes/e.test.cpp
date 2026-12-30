// Problema E: contra a soma de todos os trechos; depois, casos extremos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937_64 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 12 + 1;
        long long escala = caso % 2 ? 1 : 100000000000LL;
        auto sorteia = [&](int lim) {
            return ((long long)(rng() % (2 * lim + 1)) - lim) * escala;
        };
        vector<long long> a(n);
        for (auto& v : a) v = sorteia(10);
        long long L = sorteia(30), R = sorteia(30);
        if (L > R) swap(L, R);
        long long certo = 0;
        for (int i = 0; i < n; i++) {
            long long s = 0;
            for (int j = i; j < n; j++) {
                s += a[j];
                certo += L <= s && s <= R;
            }
        }
        string e = to_string(n) + " " + to_string(L) + " " +
                   to_string(R) + "\n";
        for (auto v : a) e += to_string(v) + " ";
        assert(roda(e + "\n") == to_string(certo) + "\n");
    }

    // N máximo, valores extremos e o intervalo mais largo: todos servem.
    const int n = 300000;
    const string lim = "1000000000000000000", mil = "1000000000000";
    for (string v : {mil, "-" + mil}) {
        string e = to_string(n) + " -" + lim + " " + lim + "\n";
        for (int i = 0; i < n; i++) e += v + " ";
        assert(roda(e + "\n") == "45000150000\n");
    }
}
