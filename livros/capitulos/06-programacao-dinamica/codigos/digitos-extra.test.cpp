#include "digitos-soma.cpp"
#include "digitos-mod.cpp"
#include "digitos-kesimo.cpp"
#include "bits-contagem.cpp"
#include "bits-pares.cpp"
int somad(ll x) { int s = 0; for (; x; x /= 10) s += x % 10; return s; }
bool bom(ll x) {
    string s = to_string(x);
    for (int i = 0; i + 1 < sz(s); i++) if (s[i] == s[i + 1]) return false;
    return true;
}
int main() {
    // soma dos dígitos
    ll acc = 0;
    for (ll x = 0; x <= 30000; x++) {
        acc += somad(x);
        assert(soma_digitos(x) == acc);
    }
    assert(soma_digitos(-1) == 0);
    assert(soma_digitos(99) == 900);           // 2 posições * 45 * 10
    // contagem módulo D com x em string
    for (int D = 1; D <= 12; D++) {
        ll c = 0;
        for (ll x = 0; x <= 3000; x++) {
            c += somad(x) % D == 0;
            assert(conta_mod(to_string(x), D) == c);
        }
    }
    assert((conta_mod("30", 4) - 1 + MOD) % MOD == 6);   // AtCoder DP S
    // k-ésimo
    vll bons;
    for (ll x = 0; sz(bons) < 5000; x++) if (bom(x)) bons.push_back(x);
    for (int k = 1; k <= 5000; k++) assert(kesimo(k) == bons[k - 1]);
    // bits
    ll tot = 0;
    for (ll n = 0; n <= 5000; n++) {
        tot += __builtin_popcountll(n);
        assert(uns_ate(n) == tot);
        for (int k = 0; k <= 14; k++) {
            ll c = 0;
            for (ll y = 0; y <= n; y++) c += __builtin_popcountll(y) == k;
            if (n % 97 == 0 || n < 200) assert(com_k_uns(n, k) == c);
        }
    }
    assert(uns_ate(7) == 12);                  // CSES Counting Bits
    ll big = (1LL << 50) - 1;                  // 50 bits livres
    assert(uns_ate(big) == 50LL << 49);
    assert(com_k_uns(big, 25) == binom(50, 25));
    assert(uns_ate(-1) == 0 && com_k_uns(-1, 0) == 0);
    // pares
    for (ll A = 0; A <= 70; A++) for (ll B = 0; B <= 70; B++) {
        ll c = 0;
        for (ll a = 0; a <= A; a++) for (ll b = 0; b <= B; b++)
            c += (a & b) == 0;
        assert(pares(A, B) == c);
    }
    assert(pares(-1, 5) == 0);
    // CF 1245F: pares em [l, r]^2 com a + b == a ^ b
    auto f = [&](ll l, ll r) {
        return pares(r, r) - 2 * pares(l - 1, r) + pares(l - 1, l - 1);
    };
    assert(f(1, 4) == 8 && f(323, 323) == 0 && f(1, 1000000) == 3439863766LL);
}
