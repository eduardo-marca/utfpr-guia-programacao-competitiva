#include "phi.cpp"
#include "crt.cpp"
#include "miller-rabin.cpp"
int main() {
    // phi
    vi f = crivo_phi(5000);
    for (int n = 1; n <= 5000; n++) {
        int c = 0;
        for (int k = 1; k <= n; k++) c += __gcd(k, n) == 1;
        assert(phi(n) == c && f[n] == c);
    }
    assert(phi(1000000007) == 1000000006 && phi(1LL << 40) == 1LL << 39);
    // expoente grande contra exponenciação direta
    mt19937_64 rng(257);
    for (int t = 0; t < 3000; t++) {
        ll a = rng() % 50, m = 1 + rng() % 200, e = rng() % 300;
        ll r = 1 % m;
        for (int i = 0; i < e; i++) r = r * a % m;
        assert(pot_expoente_grande(a, to_string(e), m) == r);
    }
    // CRT contra força bruta
    for (int t = 0; t < 20000; t++) {
        ll m1 = 1 + rng() % 30, m2 = 1 + rng() % 30, a1 = rng() % m1, a2 = rng() % m2;
        ll esp = -1, L = m1 / __gcd(m1, m2) * m2;
        for (ll x = 0; x < L; x++) if (x % m1 == a1 && x % m2 == a2) { esp = x; break; }
        auto [x, mm] = crt(a1, m1, a2, m2);
        assert(x == esp && (esp == -1 || mm == L));
    }
    // CRT com módulos grandes (mmc perto de 1e18)
    ll p1 = 999999937, p2 = 999999929;
    for (int t = 0; t < 1000; t++) {
        ll x = rng() % (p1 * p2);
        auto [r, mm] = crt({x % p1, x % p2}, {p1, p2});
        assert(r == x && mm == p1 * p2);
    }
    // Miller-Rabin contra crivo e contra divisão
    auto cr = [](u64 n) { if (n < 2) return false; for (u64 d = 2; d * d <= n; d++) if (n % d == 0) return false; return true; };
    for (u64 n = 0; n < 200000; n++) assert(eh_primo(n) == cr(n));
    for (int t = 0; t < 2000; t++) { u64 n = rng() % 1000000000000ULL; assert(eh_primo(n) == cr(n)); }
    // pseudoprimos fortes e Carmichael conhecidos
    for (u64 n : {561ULL, 1105ULL, 3215031751ULL, 3825123056546413051ULL})
        assert(!eh_primo(n));
    assert(eh_primo(1000000007) && eh_primo(998244353) && eh_primo(2305843009213693951ULL));
    assert(eh_primo(18446744073709551557ULL));     // maior primo < 2^64
    assert(!eh_primo(18446744073709551615ULL));
    assert(!eh_primo((u64)1000000007 * 998244353));
}
