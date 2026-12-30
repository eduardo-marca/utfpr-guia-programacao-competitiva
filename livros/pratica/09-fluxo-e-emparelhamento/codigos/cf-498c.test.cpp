// Compara com a busca exaustiva sobre os estados do vetor (dividindo
// sempre por um primo, o que não perde nada: dividir por v composto é
// pior que dividir por um primo de v).
#include "scripts/teste_solucao.hpp"
#include "cf-498c.cpp"
#undef main

int main() {
    assert(roda("3 2\n8 3 8\n1 2\n2 3\n") == "0\n");
    assert(roda("3 2\n8 8 8\n1 2\n2 3\n") == "3\n");
    assert(roda("3 2\n8 12 8\n1 2\n2 3\n") == "2\n");
    mt19937 rng(498);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 4 + 2;
        vll a(n + 1);
        string in;
        for (int i = 1; i <= n; i++) a[i] = rng() % 30 + 1;
        vector<pii> bons;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if ((i + j) % 2 && rng() % 2) bons.push_back({i, j});
        if (bons.empty()) continue;
        in = to_string(n) + " " + to_string(sz(bons)) + "\n";
        for (int i = 1; i <= n; i++) in += to_string(a[i]) + " ";
        in += "\n";
        for (auto [i, j] : bons) in += to_string(i) + " " + to_string(j) + "\n";
        map<vll, int> memo;
        function<int(vll&)> melhor = [&](vll& v) {
            if (memo.count(v)) return memo[v];
            int r = 0;
            for (auto [i, j] : bons)
                for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29})
                    if (v[i] % p == 0 && v[j] % p == 0) {
                        v[i] /= p, v[j] /= p;
                        r = max(r, 1 + melhor(v));
                        v[i] *= p, v[j] *= p;
                    }
            return memo[v] = r;
        };
        assert(roda(in) == to_string(melhor(a)) + "\n");
    }
}
