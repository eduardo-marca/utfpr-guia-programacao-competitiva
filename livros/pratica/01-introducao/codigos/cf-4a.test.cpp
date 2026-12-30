// Compara com a força bruta (todas as divisões) para todo w de 1 a 100.
#include "scripts/teste_solucao.hpp"
#include "cf-4a.cpp"
#undef main

int main() {
    for (int w = 1; w <= 100; w++) {
        bool ok = false;
        for (int a = 1; a < w; a++) ok |= (a % 2 == 0 && (w - a) % 2 == 0);
        assert(roda(to_string(w) + "\n") == (ok ? "YES\n" : "NO\n"));
    }
    // o caso de borda: "w par" sozinho erraria em w = 2
    assert(roda("2\n") == "NO\n");
}
