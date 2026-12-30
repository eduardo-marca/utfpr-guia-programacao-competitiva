// Problema A: contra a simulação do cancelamento, par a par, em casos
// aleatórios com poucas letras (para haver bastante YES).
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    mt19937 rng(2278);
    string entrada, esperado;
    int sim = 0;
    const int casos = 20000;
    for (int caso = 0; caso < casos; caso++) {
        string p, q;
        if (rng() % 2) p = "six";
        for (int i = rng() % 5; i > 0; i--) {  // pares que se cancelam
            char c = "sixab"[rng() % 5];
            p += c, q += c;
        }
        for (int i = rng() % 2; i > 0; i--) p += "sixab"[rng() % 5];
        for (int i = rng() % 2; i > 0; i--) q += "sixab"[rng() % 5];
        if (p.empty()) p = "a";
        if (q.empty()) q = "a";
        shuffle(p.begin(), p.end(), rng);
        shuffle(q.begin(), q.end(), rng);
        entrada += to_string(p.size()) + " " + to_string(q.size()) + "\n" +
                   p + "\n" + q + "\n";

        for (bool mudou = true; mudou;) {
            mudou = false;
            for (size_t i = 0; i < p.size() && !mudou; i++) {
                size_t j = q.find(p[i]);
                if (j == string::npos) continue;
                p.erase(i, 1), q.erase(j, 1), mudou = true;
            }
        }
        sort(p.begin(), p.end());
        bool ok = q.empty() && p == "isx";
        sim += ok;
        esperado += ok ? "YES\n" : "NO\n";
    }
    assert(sim > 1000 && sim < casos - 1000);
    assert(roda(to_string(casos) + "\n" + entrada) == esperado);
}
