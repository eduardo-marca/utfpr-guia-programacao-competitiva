// Compara com o menor de todas as rotações.
#include "scripts/teste_solucao.hpp"
#include "cses-1110.cpp"
#undef main

int main() {
    assert(roda("acab\n") == "abac\n");
    mt19937 rng(1110);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 12 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 3;
        string m = s;
        for (int i = 0; i < n; i++) m = min(m, s.substr(i) + s.substr(0, i));
        assert(roda(s + "\n") == m + "\n");
    }
}
