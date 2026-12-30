// Problema F: grades pequenas contra a contagem direta, e casos com
// N = M = Q = 2 * 10^5 em que a resposta tem fórmula.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 1 + rng() % 7, m = 1 + rng() % 7, q = 20;
        string ent = to_string(n) + " " + to_string(m) + " " + to_string(q) +
                     "\n", esperado;
        auto par = [&](int maximo) {
            int u = 1 + rng() % maximo, v = 1 + rng() % maximo;
            if (u > v) swap(u, v);
            ent += to_string(u) + " " + to_string(v) + " ";
            return make_pair(u, v);
        };
        vector<pair<int, int>> linha(n + 1);
        for (int i = 1; i <= n; i++) linha[i] = par(m);
        for (int i = 0; i < q; i++) {
            auto [a, b] = par(n);
            auto [c, d] = par(m);
            int total = 0;
            for (int y = a; y <= b; y++)
                for (int z = c; z <= d; z++)
                    total += linha[y].first <= z && z <= linha[y].second;
            esperado += to_string(total) + "\n";
        }
        assert(roda(ent + "\n") == esperado);
    }

    // Tudo preto: a resposta é a área do retângulo, até 4 * 10^10.
    // Escada (L_i = i, R_i = M): a coluna z tem z casas, nas linhas 1..z.
    const int n = 200000;
    for (bool escada : {false, true}) {
        string ent = "200000 200000 200000\n", esperado;
        for (int i = 1; i <= n; i++)
            ent += to_string(escada ? i : 1) + " 200000\n";
        for (int i = 0; i < n; i++) {
            long long a = 1 + rng() % n, b = 1 + rng() % n;
            long long c = 1 + rng() % n, d = 1 + rng() % n;
            if (i == 0) a = c = 1, b = d = n;
            if (a > b) swap(a, b);
            if (c > d) swap(c, d);
            if (escada) a = 1, b = n;
            ent += to_string(a) + " " + to_string(b) + " " + to_string(c) +
                   " " + to_string(d) + "\n";
            long long area = escada ? (c + d) * (d - c + 1) / 2
                                    : (b - a + 1) * (d - c + 1);
            esperado += to_string(area) + "\n";
        }
        assert(roda(ent) == esperado);
    }
}
