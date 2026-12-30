#include "fatoracao.cpp"
int main() {
    int N = 100000;
    vi spf(N + 1, 0);
    for (int i = 2; i <= N; i++)
        if (!spf[i]) for (int j = i; j <= N; j += i) if (!spf[j]) spf[j] = i;
    for (ll n = 1; n <= N; n++) {
        auto f = fatora(n);
        ll prod = 1;
        for (auto [p, e] : f) for (int i = 0; i < e; i++) prod *= p;
        assert(prod == n);
        for (int i = 0; i + 1 < sz(f); i++) assert(f[i].first < f[i + 1].first);
        assert(f == fatora_spf(n, spf));
        if (n <= 3000) {
            vll d;
            for (ll k = 1; k <= n; k++) if (n % k == 0) d.push_back(k);
            assert(divisores(n) == d);
            assert(num_divisores(f) == sz(d));
            assert(soma_divisores(f) == accumulate(all(d), 0LL));
        }
    }
    assert(fatora(1000000007LL * 998244353LL).size() == 2);
    assert(num_divisores(fatora(735134400)) == 1344);
}
