// Problema B: monta o começo da string para cada subconjunto mantido e
// aplica a definição de período.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

// Valores até 6: a string se repete a cada mmc(1..6) = 60 caracteres, e um
// prefixo de 240 basta para achar o período.
bool ritmica(const vector<int>& b) {
    const int L = 240;
    string s(L + 1, '0');
    for (int x : b)
        for (int i = x; i <= L; i += x) s[i] = '1';
    for (int k = 1; k <= 60; k++) {
        bool ok = true;
        for (int i = 1; i + k <= L && ok; i++) ok = s[i] == s[i + k];
        if (ok) return count(s.begin() + 1, s.begin() + 1 + k, '1') == 1;
    }
    assert(false);
    return false;
}

int main() {
    string e, certo;
    int casos = 0;
    for (int n = 1; n <= 4; n++) {
        int total = pow(6, n) + 0.5;
        for (int cod = 0; cod < total; cod++, casos++) {
            vector<int> a;
            for (int i = 0, c = cod; i < n; i++, c /= 6) a.push_back(c % 6 + 1);
            int melhor = 0;
            for (int m = 0; m < 1 << n; m++) {
                vector<int> b;
                for (int i = 0; i < n; i++)
                    if (m >> i & 1) b.push_back(a[i]);
                if ((int)b.size() > melhor && ritmica(b)) melhor = b.size();
            }
            e += to_string(n) + "\n";
            for (int x : a) e += to_string(x) + " ";
            e += "\n";
            certo += to_string(n - melhor) + "\n";
        }
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);

    // Tamanho máximo.
    e = "1\n5000\n";
    for (int i = 0; i < 5000; i++) e += to_string(1000000000 - i) + " ";
    roda(e + "\n");
}
