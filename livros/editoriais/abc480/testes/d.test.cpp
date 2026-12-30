// Problema D: contra a sequência B montada por inteiro, em todas as
// consultas possíveis, e os casos extremos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 300; caso++) {
        const int n = 1 + rng() % 8;
        vector<long long> a(n), b;
        string e;
        for (auto& x : a) {
            x = (int)(rng() % 21) - 10;
            e += to_string(x) + " ";
        }
        for (int i = 1; i <= n; i++) b.insert(b.end(), a.begin(), a.begin() + i);
        const int t = b.size();
        string esperado, consultas;
        for (int l = 1; l <= t; l++) {
            long long s = 0;
            for (int r = l; r <= t; r++) {
                s += b[r - 1];
                consultas += to_string(l) + " " + to_string(r) + "\n";
                esperado += to_string(s) + "\n";
            }
        }
        const int q = t * (t + 1) / 2;
        assert(roda(to_string(n) + " " + to_string(q) + "\n" + e + "\n" +
                    consultas) == esperado);
    }
    // N e Q máximos, com todos os valores em 10^8 e em -10^8.
    for (string v : {"100000000 ", "-100000000 "}) {
        string e = "100000 100000\n", esperado;
        for (int i = 0; i < 100000; i++) e += v;
        for (int i = 0; i < 100000; i++) {
            e += "\n1 5000050000";
            esperado += (v[0] == '-' ? "-" : "") + string("500005000000000000\n");
        }
        assert(roda(e + "\n") == esperado);
    }
}
