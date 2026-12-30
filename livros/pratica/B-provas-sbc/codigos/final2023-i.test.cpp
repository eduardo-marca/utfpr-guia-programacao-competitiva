// Contra a contagem na cadeia repetida.
#include "scripts/teste_solucao.hpp"
#include "final2023-i.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 2000; rep++) {
        int m = rng() % 8 + 1, n = rng() % 6 + 1, k = rng() % 26 + 1;
        string s, t;
        for (int i = 0; i < m; i++) s += 'a' + rng() % k;
        for (int i = 0; i < n; i++) t += s;
        ll r = 0;
        for (int i = 0; i < sz(t); i++)
            for (int j = 0; j < i; j++) r += t[j] > t[i];
        assert(roda(s + "\n" + to_string(n)) == to_string(r) + "\n");
    }
    // N = 10^12: C(N, 2) módulo 10^9 + 7.
    __int128 n = 1000000000000LL;
    ll r = (ll)(n * (n - 1) / 2 % 1000000007);
    assert(roda("ba\n1000000000000") ==
           to_string((r + (ll)(n % 1000000007)) % 1000000007) + "\n");
}
