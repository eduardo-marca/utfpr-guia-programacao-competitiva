// Problema E: contra todas as escolhas de K bolas, e um caso com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 4000; caso++) {
        const int n = 1 + rng() % 9, k = 1 + rng() % n;
        const int lim = caso % 2 ? 10 : 1000000000;
        vector<long long> a(n);
        string e = to_string(n) + " " + to_string(k) + "\n";
        for (auto& x : a) {
            x = 1 + rng() % lim;
            e += to_string(x) + " ";
        }
        long long total = 0;
        for (int m = 0; m < (1 << n); m++) {
            if (__builtin_popcount(m) != k) continue;
            long long s = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1) s += a[i];
            s %= 998244353;
            total = (total + s * s) % 998244353;
        }
        assert(roda(e + "\n") == to_string(total) + "\n");
    }

    // N máximo, com uma escolha só: a resposta é o quadrado da soma.
    const long long n = 200000;
    string e = to_string(n) + " " + to_string(n) + "\n";
    for (int i = 0; i < n; i++) e += "1000000000 ";
    const long long s = n * 1000000000 % 998244353;
    assert(roda(e + "\n") == to_string(s * s % 998244353) + "\n");
}
