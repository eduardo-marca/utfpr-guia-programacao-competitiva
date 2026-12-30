// Problema B: todas as grades com n <= 5, contra todas as escolhas de
// remoção e de direção para cada sapo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    for (int n = 1; n <= 5; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= 3;
        for (int g = 0; g < total; g++) {
            string linha[2] = {string(n, 'o'), string(n, 'o')};
            vector<pair<int, int>> sapos;
            for (int c = 0, x = g; c < n; c++, x /= 3)
                for (int l = 0; l < 2; l++)
                    if (x % 3 == l || x % 3 == 2) {
                        linha[l][c] = 'f';
                        sapos.push_back({l, c});
                    }

            // dl e dc: variação do número de sapos por linha e coluna.
            int melhor = INT_MAX, dl[2] = {}, dc[5] = {};
            function<void(int, int)> tenta = [&](int i, int removidos) {
                if (i == (int)sapos.size()) {
                    if (count(dl, dl + 2, 0) == 2 && count(dc, dc + 5, 0) == 5)
                        melhor = min(melhor, removidos);
                    return;
                }
                auto [l, c] = sapos[i];
                tenta(i + 1, removidos + 1);
                dl[l]--, dl[1 - l]++;
                tenta(i + 1, removidos);
                dl[l]++, dl[1 - l]--;
                for (int d : {c - 1, c + 1}) {
                    if (d < 0 || d >= n) continue;
                    dc[c]--, dc[d]++;
                    tenta(i + 1, removidos);
                    dc[c]++, dc[d]--;
                }
            };
            tenta(0, 0);
            string e = "1\n" + to_string(n) + "\n" + linha[0] + "\n" + linha[1];
            assert(roda(e) == to_string(melhor) + "\n");
        }
    }
}
