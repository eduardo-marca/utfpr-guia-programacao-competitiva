// Problema G: contra a definição, montando todos os textos T possíveis e
// comparando com cada preenchimento de S; depois, tamanhos máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

bool combina(char a, char b) { return a == '?' || b == '?' || a == b; }

int main() {
    mt19937 rng(1);
    // Uma resposta pequena feita à mão: 4 textos, e não 12.
    assert(roda("??\n?\n?\n") == "4\n");

    for (int caso = 0; caso < 4000; caso++) {
        int max_bloco = caso % 2 ? 3 : 8;
        auto sorteia = [&](int t) {
            string s;
            while (t--) s += "01??"[rng() % 4];
            return s;
        };
        string s = sorteia(rng() % 10 + 1);
        string x = sorteia(rng() % max_bloco + 1);
        string y = sorteia(rng() % max_bloco + 1);
        const int n = s.size();

        vector<string> ts;  // todos os T de tamanho n
        function<void(string, bool)> monta = [&](string t, bool pode_y) {
            if ((int)t.size() > n) return;
            if ((int)t.size() == n) {
                ts.push_back(t);
                return;
            }
            monta(t + x, true);
            if (pode_y) monta(t + y, false);
        };
        monta("", true);

        int certo = 0;
        for (int m = 0; m < 1 << n; m++) {
            string w;
            for (int i = 0; i < n; i++) w += char('0' + (m >> i & 1));
            auto casa = [&](const string& p) {
                for (int i = 0; i < n; i++)
                    if (!combina(p[i], w[i])) return false;
                return true;
            };
            certo += casa(s) && any_of(ts.begin(), ts.end(), casa);
        }
        assert(roda(s + "\n" + x + "\n" + y + "\n") ==
               to_string(certo) + "\n");
    }

    // Tudo livre, com X de tamanho 1: qualquer texto serve, 2^2000.
    long long pot = 1;
    for (int i = 0; i < 2000; i++) pot = pot * 2 % 998244353;
    assert(roda(string(2000, '?') + "\n?\n????????\n") ==
           to_string(pot) + "\n");
}
