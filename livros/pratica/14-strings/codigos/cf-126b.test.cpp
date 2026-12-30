// Compara com a força bruta (testa cada tamanho e cada posição do meio).
#include "scripts/teste_solucao.hpp"
#include "cf-126b.cpp"
#undef main

int main() {
    assert(roda("fixprefixsuffix\n") == "fix\n");
    assert(roda("abcdabc\n") == "Just a legend\n");
    mt19937 rng(126);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 12 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        string esp = "Just a legend";
        for (int L = n - 1; L >= 1; L--) {
            string pre = s.substr(0, L);
            if (s.substr(n - L) != pre) continue;
            bool meio = false;
            for (int i = 1; i + L < n; i++) meio |= s.compare(i, L, pre) == 0;
            if (meio) { esp = pre; break; }
        }
        assert(roda(s + "\n") == esp + "\n");
    }
}
