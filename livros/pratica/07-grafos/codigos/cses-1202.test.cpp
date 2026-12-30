// Compara com a força bruta: todos os caminhos simples de 1 a n (com
// pesos positivos, todo caminho mínimo é simples).
#include "scripts/teste_solucao.hpp"
#include "cses-1202.cpp"
#undef main

int main() {
    assert(roda("4 5\n1 4 5\n1 2 4\n2 4 5\n1 3 2\n3 4 3\n") == "5 2 1 2\n");
    mt19937 rng(1202);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 6 + 1, m = rng() % 12;
        vector<tuple<int, int, ll>> e = {{0, n - 1, 9}};
        for (int i = 0; i < m; i++)
            e.push_back({int(rng() % n), int(rng() % n), ll(rng() % 3 + 1)});
        string in = to_string(n) + " " + to_string(sz(e)) + "\n";
        for (auto [a, b, c] : e)
            in += to_string(a + 1) + " " + to_string(b + 1) + " " +
                  to_string(c) + "\n";
        ll best = LLONG_MAX, cnt = 0;
        int mn = INT_MAX, mx = 0;
        vector<bool> vis(n, false);
        function<void(int, ll, int)> go = [&](int u, ll d, int k) {
            if (u == n - 1) {
                if (d < best) best = d, cnt = 0, mn = INT_MAX, mx = 0;
                if (d == best) cnt++, mn = min(mn, k), mx = max(mx, k);
                return;   // com pesos positivos, passar por n não ajuda
            }
            vis[u] = true;
            for (auto [a, b, c] : e)       // arestas paralelas contam à parte
                if (a == u && !vis[b]) go(b, d + c, k + 1);
            vis[u] = false;
        };
        go(0, 0, 0);
        if (n == 1) best = 0, cnt = 1, mn = mx = 0;
        string esp = to_string(best) + " " + to_string(cnt) + " " +
                     to_string(mn) + " " + to_string(mx) + "\n";
        assert(roda(in) == esp);
    }
}
