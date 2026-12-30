// Problema D: contra a simulação de cada escolha, marcando as coordenadas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 7 + 1, v = rng() % 6 + 1;
        vector<int> a(n);
        string e = to_string(n) + "\n";
        for (int& x : a) {
            x = (rng() % v + 1) * (rng() % 2 ? 1 : -1);
            e += to_string(x) + " ";
        }
        size_t melhor = 0;
        for (int troca = -1; troca < n; troca++) {
            set<int> visto = {0};
            int x = 0;
            for (int i = 0; i < n; i++) {
                int d = i == troca ? -a[i] : a[i];
                for (int k = 0; k < abs(d); k++) {
                    x += d > 0 ? 1 : -1;
                    visto.insert(x);
                }
            }
            melhor = max(melhor, visto.size());
        }
        assert(roda(e + "\n") == to_string(melhor) + "\n");
    }

    // Tamanho máximo: tudo para a direita, menos o movimento do meio.
    int n = 200000;
    string e = to_string(n) + "\n";
    for (int i = 0; i < n; i++)
        e += i == n / 2 ? "-1000000000 " : "1000000000 ";
    assert(roda(e + "\n") == "200000000000001\n");
}
