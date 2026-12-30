// Verificador: os pares impressos existem, ninguém aparece duas vezes,
// e o número é o máximo (fluxo pela força bruta).
#include "scripts/teste_solucao.hpp"
#include "cses-1696.cpp"
#undef main
#include "fluxo-bruto.hpp"

int main() {
    assert(roda("3 2 4\n1 1\n1 2\n2 1\n3 1\n").substr(0, 2) == "2\n");
    {   // texto: o guloso na ordem da lista forma só 1 par
        vector<pii> ex = {{1, 1}, {1, 2}, {2, 1}, {3, 1}};
        set<int> ua, ub;
        int g = 0;
        for (auto [a, b] : ex)
            if (!ua.count(a) && !ub.count(b)) ua.insert(a), ub.insert(b), g++;
        assert(g == 1);
    }
    mt19937 rng(1696);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 6 + 1, m = rng() % 6 + 1;
        set<pii> pares;
        int k = rng() % (n * m) + 1;
        while (sz(pares) < k) pares.insert({rng() % n + 1, rng() % m + 1});
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        int N = n + m + 2, s = 0, T = N - 1;
        vector<vll> cap(N, vll(N, 0));
        for (auto [a, b] : pares) {
            in += to_string(a) + " " + to_string(b) + "\n";
            cap[a][n + b] = 1;
        }
        for (int a = 1; a <= n; a++) cap[s][a] = 1;
        for (int b = 1; b <= m; b++) cap[n + b][T] = 1;
        istringstream out(roda(in));
        int r;
        out >> r;
        assert(r == fluxo_bruto(cap, s, T));
        set<int> usados_a, usados_b;
        for (int i = 0; i < r; i++) {
            int a, b;
            out >> a >> b;
            assert(pares.count({a, b}));
            assert(usados_a.insert(a).second && usados_b.insert(b).second);
        }
    }
}
