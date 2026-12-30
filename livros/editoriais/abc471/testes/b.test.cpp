// Problema B: contra a contagem que compara todos os pares de respostas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        const int n = 1 + rng() % (caso % 10 ? 8 : 100);
        vector<string> s(n);
        string e = to_string(n) + "\n";
        for (string& x : s) {
            x.resize(1 + rng() % 3);
            for (char& c : x) c = "aAbB"[rng() % 4];
            e += x + "\n";
        }
        auto igual = [](const string& x, const string& y) {
            if (x.size() != y.size()) return false;
            for (size_t i = 0; i < x.size(); i++)
                if (x[i] != y[i] && abs(x[i] - y[i]) != 'a' - 'A')
                    return false;
            return true;
        };
        int melhor = 0;
        for (auto& x : s) {
            int c = 0;
            for (auto& y : s) c += igual(x, y);
            melhor = max(melhor, c);
        }
        assert(roda(e) == to_string(melhor) + "\n");
    }
}
