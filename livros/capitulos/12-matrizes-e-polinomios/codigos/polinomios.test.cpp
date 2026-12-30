#include "fft.cpp"
#include "multiplica-mod.cpp"
vll ingenuo(const vll& a, const vll& b, ll m) {   // m = 0: sem módulo
    if (a.empty() || b.empty()) return {};
    vll r(sz(a) + sz(b) - 1, 0);
    for (int i = 0; i < sz(a); i++)
        for (int j = 0; j < sz(b); j++)
            r[i + j] = m ? (ll)((r[i + j] + (__int128)a[i] * b[j]) % m) : r[i + j] + a[i] * b[j];
    return r;
}
int main() {
    mt19937_64 rng(13);
    for (int t = 0; t < 200; t++) {
        int n = rng() % 300, m = rng() % 300;
        if (t == 0) n = m = 2000;
        vll a(n), b(m);
        for (ll& x : a) x = (ll)(rng() % 2000001) - 1000000;
        for (ll& x : b) x = (ll)(rng() % 2000001) - 1000000;
        assert(multiplica(a, b) == ingenuo(a, b, 0));
        vll c(n), d(m);
        for (ll& x : c) x = rng() % 998244353;
        for (ll& x : d) x = rng() % 998244353;
        assert(multiplica_mod(c, d) == ingenuo(c, d, 998244353));
        ll md = t % 2 ? 1000000007 : 1 + rng() % 1000000000;
        for (ll& x : c) x = rng() % md;
        for (ll& x : d) x = rng() % md;
        assert(multiplica_qualquer(c, d, md) == ingenuo(c, d, md));
    }
    // pior caso de valores: todos = m - 1 com n grande
    vll c(1 << 15, 1000000006), d(1 << 15, 1000000006);
    vll r = multiplica_qualquer(c, d, 1000000007);
    for (int i = 0; i < sz(r); i++) {
        ll cnt = min(i, sz(r) - 1 - i) + 1;
        assert(r[i] == cnt % 1000000007);        // (-1)(-1) = 1, cnt vezes
    }
}
