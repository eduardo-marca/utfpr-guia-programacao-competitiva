// Problema D: contra Floyd-Warshall com os custos 0 e 1; depois, um caminho
// longo e um planeta com 199999 rotas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 7 + 2, m = rng() % 16 + 1;
        int s = rng() % n, t = (s + 1 + rng() % (n - 1)) % n;
        string e = to_string(n) + " " + to_string(m) + " " +
                   to_string(s + 1) + " " + to_string(t + 1) + "\n";
        vector<set<int>> viz(n);
        while (m--) {
            int a = rng() % n, b = (a + 1 + rng() % (n - 1)) % n;
            viz[a].insert(b);
            e += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        }
        vector<vector<int>> d(n, vector<int>(n, 1000));
        for (int u = 0; u < n; u++) {
            for (int v : viz[u]) d[u][v] = v != *viz[u].begin();
            d[u][u] = 0;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        int certo = d[s][t] == 1000 ? -1 : d[s][t];
        assert(roda(e) == to_string(certo) + "\n");
    }

    // Cada planeta i > 1 também tem uma rota para o planeta 1, que é a
    // grátis: avançar custa 1, menos na saída do planeta 1.
    string e = "100000 199997 1 100000\n1 2\n";
    for (int i = 2; i < 100000; i++)
        e += to_string(i) + " " + to_string(i + 1) + "\n" + to_string(i) +
             " 1\n";
    assert(roda(e) == "99998\n");

    e = "200000 199999 1 200000\n";
    for (int i = 2; i <= 200000; i++) e += "1 " + to_string(i) + "\n";
    assert(roda(e) == "1\n");
}
