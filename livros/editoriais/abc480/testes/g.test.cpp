// Problema G: contra todas as divisões em trechos de 2 ou mais elementos, e
// casos com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 6000; caso++) {
        const int n = 2 + rng() % 9, lim = caso % 2 ? 5 : 50;
        vector<int> a(n);
        string e = to_string(n) + "\n";
        for (int& x : a) {
            x = 1 + rng() % lim;
            e += to_string(x) + " ";
        }
        long long melhor = LLONG_MAX;
        for (int c = 0; c < (1 << (n - 1)); c++) {  // bit i: corta após i
            long long custo = 0;
            bool ok = true;
            for (int i = 0, ini = 0; i < n; i++) {
                if (i < n - 1 && !(c >> i & 1)) continue;
                ok &= i > ini;
                auto [mn, mx] =
                    minmax_element(a.begin() + ini, a.begin() + i + 1);
                custo += *mx - *mn;
                ini = i + 1;
            }
            if (ok) melhor = min(melhor, custo);
        }
        assert(roda(e + "\n") == to_string(melhor) + "\n");
    }

    // N máximo: crescente, decrescente e alternado entre 1 e 10^9.
    const int n = 200000;
    string cres = to_string(n) + "\n", decr = cres, alt = cres;
    for (int i = 1; i <= n; i++) {
        cres += to_string(i) + " ";
        decr += to_string(n + 1 - i) + " ";
        alt += i % 2 ? "1 " : "1000000000 ";
    }
    assert(roda(cres + "\n") == "100000\n");
    assert(roda(decr + "\n") == "100000\n");
    assert(roda(alt + "\n") == "999999999\n");
    // Exemplo do texto: cortar em pares custa 18, e o trecho único, 9.
    assert(roda("4\n1 10 1 10\n") == "9\n");
}
