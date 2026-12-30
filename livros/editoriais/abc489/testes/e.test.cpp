// Problema E: contra a marcação das casas, para cada par de planos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int m = rng() % 9 + 2;
        vector<pair<int, int>> todos;
        for (int s = 1; s <= m; s++)
            for (int l = 1; l < m; l++) todos.push_back({s, l});
        shuffle(todos.begin(), todos.end(), rng);
        // 2 <= n e m <= 2n
        int lo = max(2, (m + 1) / 2);
        int n = min<int>(todos.size(), lo + rng() % 12);
        todos.resize(n);

        string e = to_string(n) + " " + to_string(m) + "\n";
        vector<int> casas;  // máscara das casas de cada plano
        for (auto [s, l] : todos) {
            e += to_string(s) + " " + to_string(l) + "\n";
            int c = 0;
            for (int k = 0; k < l; k++) c |= 1 << (s - 1 + k) % m;
            casas.push_back(c);
        }
        long long total = 0;
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++)  // j = i: o mesmo plano duas vezes
                total += (casas[i] | casas[j]) == (1 << m) - 1;
        assert(roda(e) == to_string(total) + "\n");
    }

    // Tamanho máximo, com resposta que não cabe em int: m = 200000 e
    // todo plano deixa de fora só a casa anterior à de início.
    int n = 200000;
    string e = to_string(n) + " " + to_string(n) + "\n";
    for (int s = 1; s <= n; s++)
        e += to_string(s) + " " + to_string(n - 1) + "\n";
    assert(roda(e) == "19999900000\n");
}
