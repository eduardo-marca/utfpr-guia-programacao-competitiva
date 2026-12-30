// Compara com a definição (testa cada tamanho).
#include "scripts/teste_solucao.hpp"
#include "cses-1732.cpp"
#undef main

int main() {
    assert(roda("abcababcab\n") == "2 5\n");
    assert(roda("aaaaa\n") == "1 2 3 4\n");     // exemplo do texto
    mt19937 rng(1732);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        string esp;
        for (int k = 1; k < n; k++)
            if (s.substr(0, k) == s.substr(n - k))
                esp += (esp.empty() ? "" : " ") + to_string(k);
        assert(roda(s + "\n") == esp + "\n");
    }
}
