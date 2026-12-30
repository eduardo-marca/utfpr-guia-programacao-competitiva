// Problema A: todos os pares, com a divisão verificada pelo resto.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    auto r = [](int a, int b) {
        return roda(to_string(a) + " " + to_string(b) + "\n");
    };
    for (int a = 1; a <= 100; a++)
        for (int b = 1; b <= 100; b++) {
            set<int> valores = {a + b, a - b, a * b};
            if (a % b == 0) valores.insert(a / b);
            assert(r(a, b) == (valores.count(9) ? "Nine\n" : "Nein\n"));
        }
    // Citados no texto.
    assert(66 / 7 == 9 && r(66, 7) == "Nein\n");
    assert(r(1, 10) == "Nein\n");
}
