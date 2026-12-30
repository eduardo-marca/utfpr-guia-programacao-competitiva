#include "recorrencia.cpp"
#include "matriz.cpp"
struct Z {                                       // inteiros módulo M
    static ll M;
    ll v;
    Z(ll v = 0) : v(v % M) {}
    Z operator+(Z o) const { return Z(v + o.v); }
    Z operator*(Z o) const { return Z(v * o.v); }
};
ll Z::M = 1000000007;
struct MaxMais {                                 // semianel (max, +)
    ll v;
    MaxMais(ll v = -(ll)1e15) : v(v) {}
    MaxMais operator+(MaxMais o) const { return max(v, o.v); }
    MaxMais operator*(MaxMais o) const { return max(-(ll)1e15, v + o.v); }
};
int main() {
    // texto: Fibonacci, x^4 = 3x + 2 e f(5) = 5
    assert((mult_carac<ll>({1, 1}, {1, 1}, {1, 1}) == vll{2, 3}));
    assert(termo<ll>({1, 1}, {0, 1}, 5, 1) == 5);
    mt19937_64 rng(24);
    for (int t = 0; t < 2000; t++) {
        Z::M = t % 2 ? 1000000007 : 1000000000;
        int k = rng() % 6 + 1;
        vector<Z> c(k), f(k);
        vll cc(k), ff(k);
        for (int i = 0; i < k; i++) c[i] = cc[i] = rng() % 1000000000, f[i] = ff[i] = rng() % 1000000000;
        auto g = f;
        while (sz(g) < 60) {
            Z s;
            for (int j = 0; j < k; j++) s = s + c[j] * g[sz(g) - 1 - j];
            g.push_back(s);
        }
        for (int n : {0, 1, k, 31, 59}) assert(termo(c, f, n, Z(1)).v == g[n].v);
        if (t % 2) {
            ll n = rng() % (ll)1e18;
            assert(termo(c, f, n, Z(1)).v == recorrencia(cc, ff, n));
        }
        vector<MaxMais> mc(k), mf(k);
        for (auto& x : mc) x = (ll)(rng() % 21) - 10;
        for (auto& x : mf) x = (ll)(rng() % 21) - 10;
        auto h = mf;
        while (sz(h) < 60) {
            MaxMais s;
            for (int j = 0; j < k; j++) s = s + mc[j] * h[sz(h) - 1 - j];
            h.push_back(s);
        }
        for (int n : {0, 1, k, 59}) assert(termo(mc, mf, n, MaxMais(0)).v == h[n].v);
    }
}
