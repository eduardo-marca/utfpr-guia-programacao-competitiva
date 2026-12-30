// Problema C: contra a busca linear na lista de contas; depois, um caso com
// 200000 nomes diferentes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int q = rng() % 30 + 1, letras = rng() % 3 + 1;
        string e = to_string(q) + "\n", certo;
        vector<string> contas;
        while (q--) {
            string s;
            for (int t = rng() % 3 + 1; t > 0; t--) s += 'a' + rng() % letras;
            e += s + "\n";
            size_t i = 0;
            while (i < contas.size() && contas[i] != s) i++;
            if (i == contas.size()) contas.push_back(s);
            certo += to_string(i + 1) + "\n";
        }
        assert(roda(e) == certo);
    }

    string e = "200000\n", certo;
    for (int i = 0; i < 200000; i++) {
        string s = "aaaaaaaaaa";
        for (int j = 9, x = i; x > 0; x /= 26, j--) s[j] = 'a' + x % 26;
        e += s + "\n";
        certo += to_string(i + 1) + "\n";
    }
    assert(roda(e) == certo);
}
