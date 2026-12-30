// Compara com a DP das posições para n pequeno.
#include "scripts/teste_solucao.hpp"
#include "cf-1194d.cpp"
#undef main

int main() {
    string in, esp;
    int c = 0;
    for (int k = 3; k <= 15; k++) {
        vector<bool> vence(200, false);
        for (int x = 1; x < 200; x++)
            for (int d : {1, 2, k})
                if (d <= x && !vence[x - d]) vence[x] = true;
        for (int x = 0; x < 200; x++) {
            in += to_string(x) + " " + to_string(k) + "\n", c++;
            esp += vence[x] ? "Alice\n" : "Bob\n";
        }
    }
    assert(roda(to_string(c) + "\n" + in) == esp);
    // texto: k = 6, posições perdedoras até 14: 0 3 7 10 14
    vector<bool> v(15, false);
    vi perde;
    for (int x = 0; x < 15; x++) {
        for (int d : {1, 2, 6}) if (d <= x && !v[x - d]) v[x] = true;
        if (!v[x]) perde.push_back(x);
    }
    assert((perde == vi{0, 3, 7, 10, 14}));
}
