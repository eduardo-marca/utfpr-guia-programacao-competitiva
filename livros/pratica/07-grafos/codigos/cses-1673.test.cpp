// Compara com outra formulação: só os vértices alcançáveis de 1 que
// alcançam n importam; nesses, um ciclo positivo dá -1, e senão n - 1
// rodadas de relaxação (maximizando) dão a resposta.
#include "scripts/teste_solucao.hpp"
#include "cses-1673.cpp"
#undef main

int main() {
    assert(roda("4 5\n1 2 3\n2 4 -1\n1 3 -2\n3 4 7\n1 4 4\n") == "5\n");
    // exemplo do texto: ciclo positivo que não leva a n não importa
    assert(roda("4 4\n1 2 1\n2 3 5\n3 2 5\n1 4 3\n") == "3\n");
    assert(roda("4 4\n1 2 1\n2 3 5\n3 2 5\n2 4 3\n") == "-1\n");
    mt19937 rng(1673);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 5 + 1, m = rng() % 8;
        vector<tuple<int, int, ll>> e = {{0, n - 1, ll(rng() % 7) - 3}};
        for (int i = 0; i < m; i++)
            e.push_back({int(rng() % n), int(rng() % n), ll(rng() % 11) - 6});
        string in = to_string(n) + " " + to_string(sz(e)) + "\n";
        for (auto [a, b, x] : e)
            in += to_string(a + 1) + " " + to_string(b + 1) + " " +
                  to_string(x) + "\n";
        // alcance de 1 e até n
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) r[i][i] = true;
        for (auto [a, b, x] : e) r[a][b] = true;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (r[i][k] && r[k][j]) r[i][j] = true;
        auto util = [&](int v) { return r[0][v] && r[v][n - 1]; };
        const ll NEG = LLONG_MIN / 4;
        vll d(n, NEG);
        d[0] = 0;
        bool mudou = false;
        for (int it = 0; it < n; it++) {
            mudou = false;
            for (auto [a, b, x] : e)
                if (util(a) && util(b) && d[a] != NEG && d[a] + x > d[b])
                    d[b] = d[a] + x, mudou = true;
        }
        string esp = mudou ? "-1" : to_string(d[n - 1]);
        assert(roda(in) == esp + "\n");
    }
}
