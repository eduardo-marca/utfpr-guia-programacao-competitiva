// Contra a contagem minuto a minuto.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-i.cpp"
#undef main

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 3000; rep++) {
        int f = al(1, 9), n = al(1, f);
        vi amigos(f), p(f + 1), tipo(f + 1, 1), a(f + 1), t(f + 1), x(f + 1);
        iota(all(amigos), 1);
        shuffle(all(amigos), rng);
        string e = to_string(f) + " " + to_string(n) + "\n", resp;
        for (int i = 0; i < n; i++) {
            int k = amigos[i];
            p[k] = al(1, 5), tipo[k] = max(0, al(-1, 2));
            a[k] = al(1, 6), t[k] = al(1, 6), x[k] = al(1, f);
            e += to_string(k) + " " + to_string(p[k]) + "\n";
            if (tipo[k] == 0)
                resp += "A " + to_string(a[k]) + " " + to_string(t[k]) + "\n";
            else if (tipo[k] == 1) resp += "D\n";
            else resp += "T " + to_string(x[k]) + "\n";
        }
        vi pessoas(20, 0);
        for (int k = 1; k <= f; k++) {
            int y = k;
            for (int passo = 0; passo < 20 && tipo[y] == 2; passo++) y = x[y];
            if (tipo[y] == 0)
                for (int s = a[y]; s < a[y] + t[y]; s++) pessoas[s] += p[k];
        }
        int r = *max_element(all(pessoas));
        assert(roda(e + resp) == to_string(r) + "\n");
    }
}
