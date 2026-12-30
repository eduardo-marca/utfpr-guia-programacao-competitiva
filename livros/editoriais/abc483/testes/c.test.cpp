// Problema C: contra a recontagem de todos os votos para cada desistência.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 6 + 2, m = rng() % 12 + 1;
        string e = to_string(n) + " " + to_string(m) + "\n", s;
        vector<pair<int, int>> v(m);
        for (auto& [a, b] : v) {
            a = rng() % n + 1;
            do b = rng() % n + 1;
            while (a == b);
            e += to_string(a) + " " + to_string(b) + "\n";
        }
        for (int k = 1; k <= n; k++) {
            vector<int> votos(n + 1);
            for (auto [a, b] : v) votos[a == k ? b : a]++;
            int melhor = 0;
            for (int c = 1; c <= n; c++)
                if (c != k && (melhor == 0 || votos[c] > votos[melhor]))
                    melhor = c;
            s += to_string(melhor) + "\n";
        }
        assert(roda(e) == s);
    }

    // Tamanho máximo: todos votam em 1, com segunda opção n.
    int n = 200000;
    string e = to_string(n) + " " + to_string(n) + "\n";
    for (int i = 0; i < n; i++) e += "1 " + to_string(n) + "\n";
    string s = to_string(n) + "\n";
    for (int k = 2; k <= n; k++) s += "1\n";
    assert(roda(e) == s);
}
