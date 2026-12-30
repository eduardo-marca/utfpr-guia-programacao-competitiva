// Confere que o grafo fica fortemente conexo e que a quantidade é
// max(fontes, sumidouros), calculada por alcançabilidade.
#include "scripts/teste_solucao.hpp"
#include "cses-1685.cpp"
#undef main

vector<vector<bool>> alcanca(int n, const vector<pii>& e) {
    vector<vector<bool>> r(n, vector<bool>(n));
    for (int i = 0; i < n; i++) r[i][i] = true;
    for (auto [a, b] : e) r[a][b] = true;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    return r;
}

int main() {
    // texto: 1->2, 1->3, 4->3: 2 fontes (1, 4) e 2 sumidouros (2, 3);
    // ligar cada sumidouro a uma fonte que o alcança não basta
    {
        auto r = alcanca(4, {{0, 1}, {0, 2}, {3, 2}, {1, 0}, {2, 3}});
        assert(!r[3][0]);
        assert(roda("4 3\n1 2\n1 3\n4 3\n").substr(0, 2) == "2\n");
    }
    mt19937 rng(1685);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1, m = rng() % (2 * n);
        vector<pii> e;
        string in = to_string(n) + " " + to_string(m) + "\n";
        while (m--) {
            int a = rng() % n, b = rng() % n;
            e.push_back({a, b});
            in += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        }
        auto r = alcanca(n, e);
        int f = 0, s = 0;
        for (int v = 0; v < n; v++) {
            bool rep = true, fonte = true, sumi = true;
            for (int u = 0; u < n; u++) {
                if (u < v && r[u][v] && r[v][u]) rep = false;
                if (r[u][v] && !r[v][u]) fonte = false;
                if (r[v][u] && !r[u][v]) sumi = false;
            }
            f += rep && fonte, s += rep && sumi;
        }
        bool forte = f == 1 && s == 1;
        for (int v = 0; v < n; v++) forte = forte && r[0][v] && r[v][0];
        istringstream out(roda(in));
        int k, a, b;
        out >> k;
        assert(k == (forte ? 0 : max(f, s)));
        for (int i = 0; i < k; i++) out >> a >> b, e.push_back({a - 1, b - 1});
        r = alcanca(n, e);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) assert(r[u][v]);
    }
}
