// Problema G: contra as 2^N escolhas; contra uma DP que, para cada limite
// t, conta quantas panquecas são <= t (casos médios, que usam a NTT); e
// casos com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    auto sorteia = [&](int n, int lim, string& e) {
        vector<pair<int, int>> p(n);
        e = to_string(n) + "\n";
        for (auto& [a, b] : p) {
            do a = rng() % lim + 1, b = rng() % lim + 1;
            while (a >= b);
            e += to_string(a) + " " + to_string(b) + "\n";
        }
        return p;
    };

    for (int caso = 0; caso < 1000; caso++) {
        int n = rng() % 8 + 1;
        string e, certo;
        auto p = sorteia(n, caso % 2 ? 6 : 998244352, e);
        vector<ll> soma(n);
        for (int mask = 0; mask < 1 << n; mask++) {
            vector<int> v;
            for (int i = 0; i < n; i++)
                v.push_back(mask >> i & 1 ? p[i].second : p[i].first);
            sort(v.begin(), v.end());
            for (int k = 0; k < n; k++) soma[k] += v[k];
        }
        for (ll x : soma) certo += to_string(x % MOD) + "\n";
        assert(roda(e) == certo);
    }

    for (int caso = 0; caso < 20; caso++) {
        int n = rng() % 150 + 50, lim = rng() % 300 + 2;
        string e, certo;
        auto p = sorteia(n, lim, e);
        vector<ll> soma(n);
        for (int t = 0; t < lim; t++) {
            vector<ll> dp(n + 1);  // dp[c]: escolhas com c panquecas <= t
            dp[0] = 1;
            for (auto [a, b] : p)
                for (int c = n; c >= 0; c--) {
                    int sim = (a <= t) + (b <= t);
                    dp[c] = (dp[c] * (2 - sim) + (c ? dp[c - 1] * sim : 0)) % MOD;
                }
            // A k-ésima passa de t quando há menos de k panquecas <= t.
            ll acumulado = 0;
            for (int k = 0; k < n; k++) {
                acumulado += dp[k];
                soma[k] = (soma[k] + acumulado) % MOD;
            }
        }
        for (ll x : soma) certo += to_string(x) + "\n";
        assert(roda(e) == certo);
    }

    // As faixas [2i-1, 2i] não se cruzam: a k-ésima panqueca é sempre a k,
    // e a resposta é (4k - 1) * 2^(N-1).
    int n = 120000;
    string e = to_string(n) + "\n", certo;
    for (int k = 1; k <= n; k++) {
        e += to_string(2 * k - 1) + " " + to_string(2 * k) + "\n";
        certo += to_string((4LL * k - 1) * potencia(2, n - 1) % MOD) + "\n";
    }
    assert(roda(e) == certo);

    // Todas iguais, com tamanhos 1 e 2: a k-ésima é 2 quando saem menos de
    // k tamanhos 1. Aqui q chega a N.
    e = to_string(n) + "\n", certo = "";
    Poli fat(n + 1, 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;
    for (int k = 1; k <= n; k++) e += "1 2\n";
    ll acumulado = potencia(2, n);
    for (int k = 1; k <= n; k++) {
        ll inverso = potencia(fat[k - 1] * fat[n - k + 1], MOD - 2);
        acumulado = (acumulado + fat[n] * inverso) % MOD;
        certo += to_string(acumulado) + "\n";
    }
    assert(roda(e) == certo);
}
