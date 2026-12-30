// Compara com todas as escolhas (cartas da esquerda, ordenar e virar).
#include "scripts/teste_solucao.hpp"
#include "sbc2022-n.cpp"
#undef main

int main() {
    assert(roda("5\n9 7 2 2 9\n5 2 2 3 1\n2 1\n") == "23\n");
    // texto: com K = 2, só a frente escolheria as duas pontas (9 + 9), mas
    // com as costas do exemplo as duas da esquerda ganham: 25 contra 23
    mt19937 rng(2022);
    for (int t = 0; t < 4000; t++) {
        int n = rng() % 8 + 1, k = rng() % n + 1, l = rng() % k + 1;
        vll a(n), b(n);
        for (ll& x : a) x = rng() % 12 + 1;
        for (ll& x : b) x = rng() % 12 + 1;
        ll melhor = 0;
        for (int e = 0; e <= k; e++) {
            ll s = 0;
            vll v;
            for (int i = 0; i < n; i++)
                if (i < e || i >= n - (k - e)) s += a[i], v.push_back(b[i]);
            sort(v.rbegin(), v.rend());
            for (int i = 0; i < l; i++) s += v[i];
            melhor = max(melhor, s);
        }
        string in = to_string(n) + "\n";
        for (ll x : a) in += to_string(x) + " ";
        for (ll x : b) in += to_string(x) + " ";
        in += "\n" + to_string(k) + " " + to_string(l) + "\n";
        assert(roda(in) == to_string(melhor) + "\n");
    }
}
