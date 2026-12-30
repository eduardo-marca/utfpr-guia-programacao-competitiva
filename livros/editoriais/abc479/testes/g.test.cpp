// Problema G: casos pequenos contra todas as direções (u, v) inteiras até
// um limite que inclui as dos pontos. Para cada direção, cada ponto escolhe
// sozinho o movimento mais barato até a reta.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 2 + rng() % 5, k = 1 + rng() % 6;
        vector<int> a(n), b(n);
        string ent = to_string(n) + "\n";
        for (int& v : a) v = (int)(rng() % (2 * k + 1)) - k, ent += to_string(v) + " ";
        for (int& v : b) v = (int)(rng() % (2 * k + 1)) - k, ent += to_string(v) + " ";
        long long mp = LLONG_MAX, mq = 1;
        const int lim = 8;
        for (int u = 0; u <= lim; u++)
            for (int v = -lim; v <= lim; v++) {
                if (u == 0 && v == 0) continue;
                // Denominador comum: |u v|, ou o que não for zero.
                long long q = max(abs(u), 1) * max(abs(v), 1), p = 0;
                for (int i = 0; i < n; i++) {
                    long long det = abs(a[i] * v - b[i] * u);
                    long long custo = LLONG_MAX;
                    if (u != 0) custo = min(custo, det * (q / abs(u)));
                    if (v != 0) custo = min(custo, det * (q / abs(v)));
                    p += custo;
                }
                if (mp == LLONG_MAX || p * mq < mp * q) mp = p, mq = q;
            }
        long long g = gcd(mp, mq);
        assert(roda(ent + "\n") ==
               to_string(mp / g) + " " + to_string(mq / g) + "\n");
    }

    // Valores extremos: metade em (M, M), metade em (M, -M). Qualquer reta
    // custa pelo menos 2M para cada par.
    int n = 200000, m = 1000000;
    string ent = to_string(n) + "\n";
    for (int i = 0; i < n; i++) ent += to_string(m) + " ";
    for (int i = 0; i < n; i++) ent += to_string(i % 2 ? m : -m) + " ";
    assert(roda(ent + "\n") == to_string((long long)n * m) + " 1\n");
}
