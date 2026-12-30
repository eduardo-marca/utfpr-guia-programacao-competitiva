// Compara com a definição de período.
#include "scripts/teste_solucao.hpp"
#include "cses-1733.cpp"
#undef main

int main() {
    assert(roda("abcabca\n") == "3 6 7\n");
    mt19937 rng(1733);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        string esp;
        for (int p = 1; p <= n; p++) {
            bool ok = true;
            for (int i = 0; i + p < n; i++) ok &= s[i] == s[i + p];
            if (ok) esp += (esp.empty() ? "" : " ") + to_string(p);
        }
        assert(roda(s + "\n") == esp + "\n");
    }
}
