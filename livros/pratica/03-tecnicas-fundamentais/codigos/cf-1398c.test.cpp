// Compara com a força bruta O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cf-1398c.cpp"
#undef main

int main() {
    mt19937 rng(1398);
    for (int t = 0; t < 500; t++) {
        int casos = rng() % 4 + 1;
        string in = to_string(casos) + "\n", esp;
        while (casos--) {
            int n = rng() % 12 + 1;
            string s(n, '0');
            for (char& c : s) c = '0' + (rng() % 2 ? rng() % 3 : rng() % 10);
            ll cnt = 0;
            for (int l = 0; l < n; l++) {
                int soma = 0;
                for (int r = l; r < n; r++)
                    soma += s[r] - '0', cnt += (soma == r - l + 1);
            }
            in += to_string(n) + "\n" + s + "\n";
            esp += to_string(cnt) + "\n";
        }
        assert(roda(in) == esp);
    }
}
