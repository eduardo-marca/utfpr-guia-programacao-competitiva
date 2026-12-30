// Problema D: contra a enumeração de todos os caminhos simples, somando o
// preço das cores usadas; depois, um caminho longo com N e M máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 5 + 2, m = rng() % 9 + 1, y = rng() % 25;
        int cores = rng() % 8 + 1;
        vector<int> p(8);
        string e = to_string(n) + " " + to_string(m) + " " + to_string(y) + "\n";
        for (int& x : p) e += to_string(x = rng() % 10 + 1) + " ";
        vector<array<int, 3>> ar(m);
        for (auto& [u, v, c] : ar) {
            u = rng() % n, v = (u + 1 + rng() % (n - 1)) % n, c = rng() % cores;
            e += to_string(u + 1) + " " + to_string(v + 1) + " " +
                 to_string(c + 1) + "\n";
        }
        int certo = INT_MAX;
        function<void(int, int, int, int)> anda = [&](int u, int vis, int cs,
                                                      int passos) {
            if (u == n - 1) {
                int custo = 0;
                for (int c = 0; c < 8; c++) custo += (cs >> c & 1) * p[c];
                if (custo <= y) certo = min(certo, passos);
                return;
            }
            for (auto [a, b, c] : ar)
                for (auto [de, para] : {pair(a, b), pair(b, a)})
                    if (de == u && !(vis >> para & 1))
                        anda(para, vis | 1 << para, cs | 1 << c, passos + 1);
        };
        anda(0, 1, 0, 0);
        if (certo == INT_MAX) certo = -1;
        assert(roda(e) == to_string(certo) + "\n");
    }

    // Todas as cores são necessárias e cabem no orçamento.
    string e = "5000 4999 800000000\n";
    for (int c = 0; c < 8; c++) e += "100000000 ";
    for (int i = 1; i < 5000; i++)
        e += to_string(i) + " " + to_string(i + 1) + " " +
             to_string(i % 8 + 1) + "\n";
    assert(roda(e) == "4999\n");
}
