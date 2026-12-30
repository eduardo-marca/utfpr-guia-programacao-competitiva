// Problema C: contra todos os conjuntos de instantes para apertar o botão,
// inclusive os meios segundos, simulando a água de 1/4 em 1/4 de segundo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 1500; caso++) {
        const int t = 1 + rng() % 5, k = 1 + rng() % 4, n = 1 + rng() % 3;
        vector<int> a(n);
        string e = to_string(n) + " " + to_string(k) + " " + to_string(t) + "\n";
        for (int& x : a) {
            x = rng() % (t + 2);
            e += to_string(x) + " ";
        }
        int melhor = INT_MAX;
        for (int c = 0; c < (1 << (2 * t + 1)); c++) {
            if (__builtin_popcount(c) >= melhor) continue;
            bool ok = true;
            int ultimo = -1000000;
            for (int x = 0; x <= 4 * t && ok; x++) {  // instante x / 4
                if (x % 2 == 0 && (c >> (x / 2) & 1)) ultimo = x;
                for (int y : a)
                    if (4 * y == x) ultimo = x;
                ok = x - ultimo <= 4 * k;
            }
            if (ok) melhor = __builtin_popcount(c);
        }
        assert(roda(e + "\n") == to_string(melhor) + "\n");
    }
    // Extremos: o aperto em 0 é de Aoki; muitos apertos; K maior que T.
    assert(roda("1 1 1000000000\n0\n") == "999999999\n");
    assert(roda("1 1 1000000000\n1000000000\n") == "1000000000\n");
    assert(roda("1 1000000000 1000000000\n1000000000\n") == "1\n");
    assert(roda("1 1000000000 1000000000\n999999999\n") == "1\n");
    // Citado no texto: 4 segundos descobertos, mas em dois pedaços.
    assert(roda("1 4 8\n2\n") == "2\n");
}
