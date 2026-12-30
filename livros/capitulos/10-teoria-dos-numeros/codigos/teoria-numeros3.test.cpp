#include "pollard.cpp"
#include "raiz-primitiva.cpp"
#include "mobius.cpp"
int main() {
    mt19937_64 rng(12);
    // Pollard: todos os n pequenos e produtos de primos grandes
    for (u64 n = 1; n <= 20000; n++) {
        vector<u64> f = fatorar(n), e;
        u64 x = n;
        for (u64 d = 2; d * d <= x; d++) while (x % d == 0) e.push_back(d), x /= d;
        if (x > 1) e.push_back(x);
        assert(f == e);
    }
    vector<u64> grandes = {1000000007, 998244353, 4294967291ULL, 1000000000039ULL, 3, 2};
    for (int t = 0; t < 300; t++) {
        vector<u64> e;
        u64 n = 1;
        while (true) {
            u64 p = grandes[rng() % sz(grandes)];
            if ((u128)n * p >= ((u128)1 << 64)) break;
            n *= p, e.push_back(p);
        }
        sort(all(e));
        assert(fatorar(n) == e);
    }
    assert(fatorar(18446744073709551615ULL) ==
           vector<u64>({3, 5, 17, 257, 641, 65537, 6700417}));
    // logaritmo discreto contra busca linear (m quaisquer)
    for (int t = 0; t < 3000; t++) {
        ll m = 1 + rng() % 300, a = rng() % 300, b = rng() % 300;
        ll e = -1, p = 1 % m;
        for (ll x = 0; x < 2 * m + 5; x++, p = p * (a % m) % m)
            if (p == b % m) { e = x; break; }
        assert(log_discreto(a, b, m) == e);
    }
    // ordem e raiz primitiva
    for (ll m = 1; m <= 600; m++) {
        ll ph = phi(m);
        for (ll a = 1; a < m; a++) {
            if (gcd(a, m) != 1) continue;
            ll t = 1, p = a % m;
            while (p != 1 % m) p = p * a % m, t++;
            assert(ordem(a, m) == t);
        }
        bool existe = false;
        for (ll a = 1; a < max(m, 2LL); a++) if (gcd(a, m) == 1 && ordem(a, m) == ph) existe = true;
        if (m == 1) continue;
        ll g = raiz_primitiva(m);
        if (!existe) assert(g == -1);
        else assert(g > 0 && ordem(g, m) == ph);
    }
    // raiz k-ésima módulo primo
    for (ll p : {2, 3, 7, 13, 101, 997}) {
        for (ll k = 1; k <= 6; k++)
            for (ll a = 0; a < p; a++) {
                bool existe = false;
                for (ll x = 0; x < p; x++) if (pot_mod(x, k, p) == a) existe = true;
                ll x = raiz_k(k, a, p);
                if (!existe) assert(x == -1);
                else assert(x >= 0 && pot_mod(x, k, p) == a);
            }
    }
    // Möbius e blocos
    vi mu = crivo_mu(3000);
    vll pre(3001, 0);
    for (int i = 1; i <= 3000; i++) pre[i] = pre[i - 1] + mu[i];
    for (int x = 1; x <= 3000; x++) {
        int s = 0;                                   // soma de mu(d), d | x
        for (int d = 1; d <= x; d++) if (x % d == 0) s += mu[d];
        assert(s == (x == 1));
    }
    for (ll n = 1; n <= 300; n++) {
        ll d = 0, c = 0;
        for (ll i = 1; i <= n; i++) for (ll j = 1; j <= i; j++) d += i % j == 0;
        for (ll x = 1; x <= n; x++) for (ll y = 1; y <= n; y++) c += gcd(x, y) == 1;
        assert(soma_num_divisores(n) == d && pares_coprimos(n, pre) == c);
    }
}
