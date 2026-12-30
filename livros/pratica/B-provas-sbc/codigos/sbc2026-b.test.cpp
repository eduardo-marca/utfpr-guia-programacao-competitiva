// Contra uma DP valor a valor.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-b.cpp"
#undef main

int main() {
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    const ll MOD = 1e9 + 7;
    for (int rep = 0; rep < 1000; rep++) {
        int n = al(1, 7), V = al(1, 14);
        if (rep < 5) n = 300, V = 900;             // números grandes
        string e = to_string(n) + "\n";
        vll dp(V + 1, 0);                          // dp[x]: o último vale x
        for (int i = 0; i < n; i++) {
            int l = al(1, V), r = al(1, V);
            if (l > r) swap(l, r);
            if (rep < 5) l = al(1, 100), r = al(800, V);
            e += to_string(l) + " " + to_string(r) + "\n";
            vll novo(V + 1, 0);
            ll soma = i == 0;
            for (int x = 1; x <= V; x++) {
                if (l <= x && x <= r) novo[x] = soma;
                soma = (soma + dp[x]) % MOD;
            }
            dp = novo;
        }
        ll r = 0;
        for (ll x : dp) r += x;
        assert(roda(e) == to_string(r % MOD) + "\n");
    }
    // 1..10^9 duas vezes: C(10^9, 2)
    ll c = (ll)1e9 * ((ll)1e9 - 1) / 2 % MOD;
    assert(roda("2\n1 1000000000\n1 1000000000\n") == to_string(c) + "\n");
}
