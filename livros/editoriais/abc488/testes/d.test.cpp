// Problema D: contra a simulação de cada par por n^2 operações, mais que
// o número de pares de salas distintas (depois disso, tudo se repete).
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 11 + 2;
        vector<int> p(n);
        // Metade dos casos: só caminhos longos até o fim (cauda grande).
        for (int i = 0; i < n; i++)
            p[i] = caso % 2 ? rng() % n : max(0, i - 1 - int(rng() % 2));
        string e = to_string(n) + "\n";
        for (int x : p) e += to_string(x + 1) + " ";

        long long certo = 0;
        for (int x = 0; x < n; x++)
            for (int y = x + 1; y < n; y++) {
                int a = x, b = y;
                bool juntos = false;
                for (int op = 0; op < n * n; op++) {
                    a = p[a], b = p[b];
                    juntos |= (a == b);
                }
                certo += juntos;
            }
        assert(roda(e) == to_string(certo) + "\n");
    }

    // Caso grande: fila 1 <- 2 <- ... <- n. Todos acabam na sala 1.
    int n = 200000;
    string e = to_string(n) + "\n1";
    for (int i = 1; i < n; i++) e += " " + to_string(i);
    assert(roda(e) == to_string(n * (n - 1LL) / 2) + "\n");
}
