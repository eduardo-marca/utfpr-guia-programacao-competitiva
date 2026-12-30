// Problema B: contra o conjunto dos pontos de altura K, com a abscissa
// guardada como fração exata; depois, uma poligonal com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 7 + 2, lim = rng() % 6 + 2, k = rng() % (lim + 1) + 1;
        vector<int> a(n);
        string e = to_string(n) + " " + to_string(k) + "\n";
        for (int i = 0; i < n; i++) {
            do a[i] = rng() % lim + 1;
            while (i > 0 && a[i] == a[i - 1]);
            e += to_string(a[i]) + " ";
        }
        // O segmento i cruza a altura k em x = i + (k - a[i]) / (a[i+1] - a[i]).
        set<pair<int, int>> xs;
        for (int i = 0; i + 1 < n; i++) {
            int num = k - a[i], den = a[i + 1] - a[i];
            if (den < 0) num = -num, den = -den;
            if (num < 0 || num > den) continue;
            num += i * den;
            int g = gcd(num, den);
            xs.insert({num / g, den / g});
        }
        assert(roda(e + "\n") == to_string(xs.size()) + "\n");
    }

    string e = "100 50\n";
    for (int i = 0; i < 100; i++) e += i % 2 ? "100 " : "1 ";
    assert(roda(e + "\n") == "99\n");
}
