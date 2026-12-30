// Verifica que a saída é um palíndromo de s com o maior tamanho
// possível (força bruta O(n^3)); qualquer um dos maiores é aceito.
#include "scripts/teste_solucao.hpp"
#include "cses-1111.cpp"
#undef main

int main() {
    assert(roda("aybabtu\n") == "bab\n");
    mt19937 rng(1111);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 14 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 3;
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++) {
                string u = s.substr(i, j - i + 1), r = u;
                reverse(all(r));
                if (u == r) best = max(best, j - i + 1);
            }
        string out = roda(s + "\n");
        out.pop_back();
        string r = out;
        reverse(all(r));
        assert(sz(out) == best && out == r && s.find(out) != string::npos);
    }
}
