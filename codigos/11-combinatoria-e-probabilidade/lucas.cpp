// Teorema de Lucas: C(n, k) mod p, p primo PEQUENO (p <= ~1e6), n e k
// até 1e18. Escreve n e k na base p e multiplica C(n_i, k_i) dígito a
// dígito. Pré-cálculo O(p); consulta O(log_p n).
struct Lucas {
    ll p;
    vll fat, ifat;
    Lucas(ll p) : p(p), fat(p), ifat(p) {
        fat[0] = 1;
        for (ll i = 1; i < p; i++) fat[i] = fat[i - 1] * i % p;
        ifat[p - 1] = pot(fat[p - 1], p - 2);
        for (ll i = p - 1; i > 0; i--) ifat[i - 1] = ifat[i] * i % p;
    }
    ll pot(ll a, ll e) {
        ll r = 1;
        for (a %= p; e > 0; e >>= 1, a = a * a % p)
            if (e & 1) r = r * a % p;
        return r;
    }
    ll pequeno(ll n, ll k) {                    // n, k < p
        if (k < 0 || k > n) return 0;
        return fat[n] * ifat[k] % p * ifat[n - k] % p;
    }
    ll C(ll n, ll k) {
        if (k < 0 || k > n) return 0;
        ll r = 1;
        for (; n > 0 || k > 0; n /= p, k /= p) {
            r = r * pequeno(n % p, k % p) % p;
            if (r == 0) break;
        }
        return r;
    }
};
