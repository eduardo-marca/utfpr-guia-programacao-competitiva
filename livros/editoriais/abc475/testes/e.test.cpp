// Problema E: casos aleatórios pequenos contra a simulação literal do
// procedimento; e um caso com N, K e Q máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 1 + rng() % 8, m = 1 + rng() % n, k = 1 + rng() % 5, q = 8;
        auto sorteia = [&] {
            string s(k, 'x');
            for (char& c : s) if (rng() % 2) c = 'o';
            return s;
        };
        string t = sorteia(), esperado;
        vector<string> s(n);
        ostringstream ent;
        ent << n << ' ' << m << ' ' << k << '\n' << t << '\n';
        for (string& x : s) x = sorteia(), ent << x << '\n';
        ent << q << '\n';
        while (q--) {
            int i = rng() % n, j = rng() % k;
            ent << i + 1 << ' ' << j + 1 << '\n';
            s[i][j] = s[i][j] == 'o' ? 'x' : 'o';
            vector<int> situacao(n, 0);  // 1: classificado; -1: eliminado
            for (int c = 0; c < k; c++) {
                int soma = 0;
                for (int p = 0; p < n; p++)
                    soma += situacao[p] == 1 ||
                            (situacao[p] == 0 && s[p][c] == t[c]);
                for (int p = 0; p < n; p++) {
                    if (situacao[p] != 0) continue;
                    if (soma <= m && s[p][c] == t[c]) situacao[p] = 1;
                    if (soma > m && s[p][c] != t[c]) situacao[p] = -1;
                }
            }
            esperado += situacao[i] == 1 ? "Yes\n" : "No\n";
        }
        assert(roda(ent.str()) == esperado);
    }

    // N, K e Q máximos. Com M = N, passa quem acerta alguma questão. Todos
    // começam errando tudo, e cada consulta corrige a questão 1.
    const int n = 30000, k = 200, q = 50000;
    ostringstream ent;
    ent << n << ' ' << n << ' ' << k << '\n' << string(k, 'o') << '\n';
    for (int i = 0; i < n; i++) ent << string(k, 'x') << '\n';
    ent << q << '\n';
    string esperado;
    for (int i = 0; i < q; i++) {
        ent << i % n + 1 << " 1\n";
        esperado += i < n ? "Yes\n" : "No\n";
    }
    assert(roda(ent.str()) == esperado);
}
