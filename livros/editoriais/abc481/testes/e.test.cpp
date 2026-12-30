// Problema E: contra o teste de todas as retas de direção inteira pequena
// (entre duas estrelas vizinhas há sempre a direção da soma delas); depois,
// um caso com N e coordenadas grandes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rodada = 0; rodada < 300; rodada++) {
        string e = "10\n", certo;
        for (int caso = 0; caso < 10; caso++) {
            vector<pair<int, int>> p;
            int n = rng() % 9 + 1;
            while ((int)p.size() < n) {
                int x = rng() % 9 - 4, y = rng() % 9 - 4;
                bool serve = x != 0 || y != 0;
                for (auto [a, b] : p) serve &= a * y - b * x != 0;
                if (serve) p.push_back({x, y});
            }
            e += to_string(n) + "\n";
            for (auto [x, y] : p) e += to_string(x) + " " + to_string(y) + "\n";
            int melhor = 0;
            for (int dx = -8; dx <= 8; dx++)
                for (int dy = -8; dy <= 8; dy++) {
                    int lado = 0;
                    bool passa = false;
                    for (auto [x, y] : p) {
                        int c = dx * y - dy * x;
                        passa |= c == 0;
                        lado += c > 0;
                    }
                    if (!passa) melhor = max(melhor, lado);
                }
            certo += to_string(melhor) + "\n";
        }
        assert(roda(e) == certo);
    }

    // Todas as estrelas no semiplano x > 0, com ângulos muito próximos.
    string e = "1\n200000\n";
    for (int i = 0; i < 200000; i++)
        e += "1000000000 " + to_string(1000000000 - i) + "\n";
    assert(roda(e) == "200000\n");
}
