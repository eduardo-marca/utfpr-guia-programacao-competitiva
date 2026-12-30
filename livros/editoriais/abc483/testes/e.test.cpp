// Problema E: contra a comparação de todos os pares.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 20 + 2, m = rng() % 5 + 2, letras = rng() % 3 + 1;
        if (caso % 10 == 0) letras = 26;
        vector<string> s(n, string(m, 'a'));
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (string& t : s) {
            for (char& c : t) c = 'z' - rng() % letras;
            e += t + "\n";
        }
        int total = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int d = 0;
                for (int k = 0; k < m; k++) d += s[i][k] != s[j][k];
                total += d <= 2;
            }
        assert(roda(e) == to_string(total) + "\n");
    }

    // Tamanho máximo, com todas as strings iguais: a resposta não cabe em int.
    int n = 200000;
    string e = to_string(n) + " 6\n";
    for (int i = 0; i < n; i++) e += "zzzzzz\n";
    assert(roda(e) == "19999900000\n");
}
