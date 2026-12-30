// Problema C: todas as strings de a e b com |S| <= 8 e |T| <= 4, com todos
// os intervalos, contra a busca direta; e casos com |S| = 4 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    auto palavra = [](int tam, int bits) {
        string s;
        for (int i = 0; i < tam; i++) s += bits >> i & 1 ? 'b' : 'a';
        return s;
    };
    for (int n = 1; n <= 8; n++)
        for (int bs = 0; bs < 1 << n; bs++)
            for (int m = 1; m <= 4; m++)
                for (int bt = 0; bt < 1 << m; bt++) {
                    string s = palavra(n, bs), t = palavra(m, bt);
                    string ent = to_string(n * (n + 1) / 2) + "\n" + s +
                                 "\n" + t + "\n", esperado;
                    for (int l = 1; l <= n; l++)
                        for (int r = l; r <= n; r++) {
                            ent += to_string(l) + " " + to_string(r) + "\n";
                            bool tem = s.substr(l - 1, r - l + 1).find(t) !=
                                       string::npos;
                            esperado += tem ? "Yes\n" : "No\n";
                        }
                    assert(roda(ent) == esperado);
                }

    // S só com a: a resposta depende apenas do tamanho do intervalo.
    const int n = 400000, q = 200000;
    mt19937 rng(1);
    for (string t : {string(10, 'a'), string(9, 'a') + "b"}) {
        string ent = to_string(q) + "\n" + string(n, 'a') + "\n" + t + "\n";
        string esperado;
        for (int i = 0; i < q; i++) {
            int l = 1 + rng() % n, r = min<int>(n, l + rng() % 20);
            ent += to_string(l) + " " + to_string(r) + "\n";
            bool tem = t.back() == 'a' && r - l + 1 >= 10;
            esperado += tem ? "Yes\n" : "No\n";
        }
        assert(roda(ent) == esperado);
    }
}
