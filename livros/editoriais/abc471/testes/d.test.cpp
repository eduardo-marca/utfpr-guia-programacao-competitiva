// Problema D: contra a simulação que atualiza todas as baterias a cada
// unidade de tempo, e um caso com Q máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        const int q = 1 + rng() % 12, v = 1 + rng() % 15;
        string e = to_string(q) + " " + to_string(v) + "\n", esperado;
        vector<int> carga;
        for (int i = 0, t = 0; i < q; i++) {
            for (int passo = 1 + rng() % 4; passo > 0; passo--) {
                t++;
                for (int& x : carga) x = min(x + 1, v);
            }
            if (rng() % 5 < 3) {
                int w = rng() % (v + 1);
                carga.push_back(w);
                e += "1 " + to_string(t) + " " + to_string(w) + "\n";
            } else {
                e += "2 " + to_string(t) + "\n";
                if (carga.empty()) {
                    esperado += "-1\n";
                } else {
                    auto it = max_element(carga.begin(), carga.end());
                    esperado += to_string(*it) + "\n";
                    carga.erase(it);
                }
            }
        }
        assert(roda(e) == esperado);
    }

    // Q máximo: 150000 baterias vazias entram e depois todas saem. A i-ésima
    // entra em i e sai em 150000 + i.
    const int m = 150000;
    string e = to_string(2 * m) + " 1000000000\n", esperado;
    for (int i = 1; i <= m; i++) e += "1 " + to_string(i) + " 0\n";
    for (int i = 1; i <= m; i++) {
        e += "2 " + to_string(m + i) + "\n";
        esperado += to_string(m) + "\n";
    }
    assert(roda(e) == esperado);
}
