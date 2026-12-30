// Contra uma amostra fina de pontos da circunferência.
#include "scripts/teste_solucao.hpp"
#include "final2023-h.cpp"
#undef main

int main() {
    mt19937 rng(1);
    int cobertos = 0;
    for (int rep = 0; rep < 400; rep++) {
        int n = rng() % 12 + 1, m = 6;
        ld raio = 3 + (rng() % 600) / 100.0L;
        // Livre: o ponto está do lado da origem em todas as retas.
        const int P = 20000;
        vector<bool> livre(P, true);
        string e = to_string(n) + " " + to_string((double)raio) + "\n";
        string r[2] = {"*", "*"};        // com folga para mais e para menos
        vector<bool> folga(P, true);
        for (int i = 1; i <= n; i++) {
            ll a, b, c, d;
            do {
                a = (int)(rng() % 13) - m, b = (int)(rng() % 13) - m;
                c = (int)(rng() % 13) - m, d = (int)(rng() % 13) - m;
            } while (a * d == b * c);
            e += to_string(a) + " " + to_string(b) + " " + to_string(c) +
                 " " + to_string(d) + "\n";
            ll z = a * d - b * c;
            for (int k = 0; k < P; k++) {
                ld t = 2 * acosl(-1.0L) * k / P;
                ld x = raio * cosl(t), y = raio * sinl(t);
                ld w = (a - x) * (d - y) - (b - y) * (c - x);
                if (z < 0) w = -w;
                if (w < 0) livre[k] = false;
                if (w < 0.05L) folga[k] = false;
            }
            if (r[0] == "*" && !count(all(livre), true)) r[0] = to_string(i);
            if (r[1] == "*" && !count(all(folga), true)) r[1] = to_string(i);
        }
        if (r[0] != r[1]) continue;      // caso apertado: a amostra não decide
        cobertos += r[0] != "*";
        assert(roda(e) == r[0] + "\n");
    }
    assert(cobertos > 50);
}
