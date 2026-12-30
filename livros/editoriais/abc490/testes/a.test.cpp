// Problema A: contra a soma item por item, com todas as quantidades até 20
// e preços variados, mais o caso extremo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int main() {
    for (int a : {1, 7, 1500, 10000})
        for (int b : {1, 3, 300, 10000})
            for (int x = 0; x <= 20; x++)
                for (int y = 0; y <= 20; y++) {
                    int total = 0;
                    for (int i = 0; i < x; i++) total += a;
                    for (int i = 0; i < y; i++) total += b;
                    string e = to_string(a) + " " + to_string(b) + " " +
                               to_string(x) + " " + to_string(y) + "\n";
                    assert(roda(e) == to_string(total) + "\n");
                }
    assert(roda("10000 10000 100 100\n") == "2000000\n");
}
