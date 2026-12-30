// Problema G: 2000 casos com n <= 5, contra todos os conjuntos de consultas
// diretas; depois, casos com n, m e q máximos, contra o número de cortes
// ligados calculado na mão.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    // obtem[n][s]: intervalos obtidos a partir das consultas diretas em s.
    vector<vector<int>> obtem(6);
    int id[6][6][6] = {};
    for (int n = 1; n <= 5; n++) {
        int k = 0;
        for (int l = 1; l <= n; l++)
            for (int r = l; r <= n; r++) id[n][l][r] = k++;
        obtem[n].resize(1 << k);
        for (int s = 0; s < 1 << k; s++) {
            int f = s;
            for (int tam = 2; tam <= n; tam++)
                for (int l = 1; l + tam - 1 <= n; l++)
                    for (int r = l + tam - 1, c = l; c < r; c++)
                        if ((f >> id[n][l][c] & 1) && (f >> id[n][c + 1][r] & 1))
                            f |= 1 << id[n][l][r];
            obtem[n][s] = f;
        }
    }

    mt19937 rng(2272);
    auto sorteia = [&](int l, int r) { return int(rng() % (r - l + 1)) + l; };
    for (int caso = 0; caso < 2000; caso++) {
        int n = sorteia(1, 5), m = sorteia(1, 6), q = sorteia(1, 5);
        string e = "1\n" + to_string(n) + " " + to_string(m) + " " +
                   to_string(q) + "\n", certo;
        vector<int> pedido(m);
        auto novo = [&](int p) {
            int l = sorteia(1, n), r = sorteia(l, n);
            pedido[p] = id[n][l][r];
            e += to_string(l) + " " + to_string(r) + "\n";
        };
        auto responde = [&]() {
            int quer = 0, melhor = INT_MAX;
            for (int p : pedido) quer |= 1 << p;
            for (int s = 0; s < (int)obtem[n].size(); s++)
                if ((obtem[n][s] & quer) == quer)
                    melhor = min(melhor, __builtin_popcount(s));
            certo += to_string(melhor) + "\n";
        };
        for (int p = 0; p < m; p++) novo(p);
        responde();
        for (int i = 0; i < q; i++) {
            int p = sorteia(0, m - 1);
            e += to_string(p + 1) + " ";
            novo(p);
            responde();
        }
        assert(roda(e) == certo);
    }

    // Tamanho máximo: começa com [i, i] para todo i (n consultas) e troca
    // um por um por [1, n]. A primeira troca não muda a resposta; cada uma
    // das seguintes tira 1, até sobrar só [1, n].
    int n = 200000;
    string e = "1\n200000 200000 200000\n", certo = to_string(n) + "\n";
    for (int i = 1; i <= n; i++)
        e += to_string(i) + " " + to_string(i) + "\n";
    for (int i = 1; i <= n; i++) {
        e += to_string(i) + " 1 " + to_string(n) + "\n";
        certo += to_string(n - i + 1) + "\n";
    }
    assert(roda(e) == certo);
}
