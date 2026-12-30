// Compara com a força bruta: para cada voo, Floyd-Warshall de 1 até a
// origem dele e do destino dele até n, com esse voo pela metade.
#include "scripts/teste_solucao.hpp"
#include "cses-1195.cpp"
#undef main

int main() {
    assert(roda("3 4\n1 2 3\n2 3 1\n1 3 7\n2 1 5\n") == "2\n");
    // exemplo do texto: sem cupom, a melhor rota custa 6 (1-2-4); com o
    // cupom, o voo direto de 7 sai por 3
    assert(roda("3 3\n1 2 3\n2 3 3\n1 3 7\n") == "3\n");
    mt19937 rng(1195);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 5 + 2, m = rng() % 9 + 1;
        string in = to_string(n) + " " + to_string(m + 1) + "\n";
        const ll I = LLONG_MAX / 4;
        vector<vll> d(n, vll(n, I));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        vector<tuple<int, int, ll>> e;
        e.push_back({0, n - 1, 1000000000});   // garante uma rota
        for (int i = 0; i < m; i++)
            e.push_back({int(rng() % n), int(rng() % n), ll(rng() % 20 + 1)});
        for (auto [a, b, c] : e) {
            in += to_string(a + 1) + " " + to_string(b + 1) + " " +
                  to_string(c) + "\n";
            d[a][b] = min(d[a][b], c);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        ll best = I;
        for (auto [a, b, c] : e)
            if (d[0][a] < I && d[b][n - 1] < I)
                best = min(best, d[0][a] + c / 2 + d[b][n - 1]);
        assert(roda(in) == to_string(best) + "\n");
    }
}
