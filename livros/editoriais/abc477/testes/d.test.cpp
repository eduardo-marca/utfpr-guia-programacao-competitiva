// Problema D: casos aleatórios pequenos contra a simulação direta, e um
// caso com N = Q = 3 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 50000; caso++) {
        int n = 1 + rng() % 5, q = 1 + rng() % 15;
        string ent = to_string(n) + " " + to_string(q) + "\n";
        string cor(n, 'a');
        vector<int> coberto(n, 0);
        for (int i = 0; i < q; i++) {
            if (rng() % 2) {
                int x = rng() % n;
                coberto[x] ^= 1;
                ent += "1 " + to_string(x + 1) + "\n";
            } else {
                char c = 'a' + rng() % 26;
                for (int x = 0; x < n; x++)
                    if (!coberto[x]) cor[x] = c;
                ent += string("2 ") + c + "\n";
            }
        }
        assert(roda(ent) == cor + "\n");
    }

    // Cobre um quadrado por vez e pinta o resto: a cor do quadrado x é a
    // da pintura feita logo antes de ele ser coberto.
    const int n = 300000;
    string ent = to_string(n) + " " + to_string(n) + "\n";
    string esperado(n, 'a');
    char ultima = 'a';
    for (int x = 0; x < n / 2; x++) {
        esperado[x] = ultima;
        ultima = 'a' + rng() % 26;
        ent += "1 " + to_string(x + 1) + "\n2 " + ultima + "\n";
    }
    for (int x = n / 2; x < n; x++) esperado[x] = ultima;
    assert(roda(ent) == esperado + "\n");
}
