// Compara com a busca ingênua.
#include "scripts/teste_solucao.hpp"
#include "cses-1753.cpp"
#undef main

int main() {
    assert(roda("saippuakauppias\npp\n") == "2\n");
    assert(roda("aaaaa\naa\n") == "4\n");       // com sobreposição
    mt19937 rng(1753);
    for (int t = 0; t < 2000; t++) {
        string a(rng() % 15 + 1, 'a'), b(rng() % 4 + 1, 'a');
        for (char& c : a) c = 'a' + rng() % 2;
        for (char& c : b) c = 'a' + rng() % 2;
        int c = 0;
        for (int i = 0; i + sz(b) <= sz(a); i++) c += a.compare(i, sz(b), b) == 0;
        assert(roda(a + "\n" + b + "\n") == to_string(c) + "\n");
    }
}
