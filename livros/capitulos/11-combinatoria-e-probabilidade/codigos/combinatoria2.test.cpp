#include "lucas.cpp"
#include "inclusao-exclusao.cpp"
#include "sequencias.cpp"
#include "esperanca.cpp"
int main() {
    // Lucas contra o triângulo de Pascal exato mod p
    for (ll p : {2, 3, 5, 7, 13}) {
        Lucas L(p);
        vector<vll> pas(200, vll(200, 0));
        for (int n = 0; n < 200; n++) {
            pas[n][0] = 1 % p;
            for (int k = 1; k <= n; k++) pas[n][k] = (pas[n - 1][k - 1] + pas[n - 1][k]) % p;
        }
        for (int n = 0; n < 200; n++) for (int k = -1; k <= n + 1; k++)
            assert(L.C(n, k) == (k >= 0 && k <= n ? pas[n][k] : 0));
    }
    Lucas L7(1000003);
    assert(L7.C(1000003, 1) == 0 && L7.C(5, 2) == 10);
    // inclusão-exclusão
    mt19937_64 rng(263);
    for (int t = 0; t < 300; t++) {
        ll n = rng() % 3000;
        int k = 1 + rng() % 5;
        vll a(k);
        for (ll& x : a) x = 1 + rng() % 40;
        ll c = 0;
        for (ll x = 1; x <= n; x++) {
            bool ok = false;
            for (ll y : a) if (x % y == 0) ok = true;
            c += ok;
        }
        assert(divisiveis_por_algum(n, a) == c);
        ll m = 1 + rng() % 500, c2 = 0;
        for (ll x = 1; x <= n; x++) c2 += __gcd(x, m) == 1;
        assert(coprimos_ate(n, m) == c2);
    }
    assert(divisiveis_por_algum(1000000000000000000LL, {1000000007LL, 998244353LL, 999999937LL}) > 0);
    // desarranjos e sobrejetoras por força bruta
    const ll P = 1000000007;
    vll d = desarranjos(9, P);
    for (int n = 0; n <= 8; n++) {
        vi p(n); iota(all(p), 0);
        ll c = 0;
        do { bool ok = true; for (int i = 0; i < n; i++) if (p[i] == i) ok = false; c += ok; } while (next_permutation(all(p)));
        assert(d[n] == c);
    }
    auto S2 = stirling2(10, P);
    auto s1 = stirling1(10, P);
    vll B = bell(10, P), cat = catalan(10, P);
    for (int n = 0; n <= 6; n++)
        for (int k = 0; k <= 5; k++) {
            vll bk(k + 1);
            for (int j = 0; j <= k; j++) { ll b = 1; for (int i = 0; i < j; i++) b = b * (k - i) / (i + 1); bk[j] = b; }
            // força bruta: funções de n em k sobrejetoras
            ll c = 0, tot = 1;
            for (int i = 0; i < n; i++) tot *= k;
            for (ll f = 0; f < tot; f++) {
                ll x = f; int mask = 0;
                for (int i = 0; i < n; i++) mask |= 1 << (x % k), x /= max(k, 1);
                c += mask == (1 << k) - 1;
            }
            if (k == 0) c = (n == 0);
            assert(sobrejetoras(n, k, bk, P) == c);
            // sobrejetoras = k! S2(n, k)
            ll f = 1; for (int i = 2; i <= k; i++) f *= i;
            if (k <= n || n == 0) assert(c == f * S2[n][k] % P || (k > n && c == 0));
        }
    // Bell = soma de Stirling 2; Stirling 1 soma n!; Catalan conhecidos
    for (int n = 0; n <= 10; n++) {
        ll sb = 0, ss = 0, f = 1;
        for (int k = 0; k <= n; k++) sb += S2[n][k], ss += s1[n][k];
        for (int i = 2; i <= n; i++) f *= i;
        assert(B[n] == sb && ss == f);
    }
    vll catk = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796};
    assert(cat == catk);
    // Stirling 1: permutações por número de ciclos (força bruta n <= 7)
    for (int n = 0; n <= 7; n++) {
        vll cnt(n + 1, 0);
        vi p(n); iota(all(p), 0);
        do {
            vector<bool> vis(n, false); int c = 0;
            for (int i = 0; i < n; i++) if (!vis[i]) { c++; for (int j = i; !vis[j]; j = p[j]) vis[j] = true; }
            cnt[c]++;
        } while (next_permutation(all(p)));
        for (int k = 0; k <= n; k++) assert(s1[n][k] == cnt[k]);
    }
    // esperanças contra força bruta
    for (int n = 1; n <= 4; n++) for (int k = 1; k <= 5; k++) {
        ld e = 0; ll tot = 1;
        for (int i = 0; i < n; i++) tot *= k;
        for (ll f = 0; f < tot; f++) { ll x = f; int mx = 0; for (int i = 0; i < n; i++) mx = max<int>(mx, x % k + 1), x /= k; e += mx; }
        assert(fabsl(e / tot - maximo_esperado(n, k)) < 1e-12);
    }
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 4;
        vll r(n);
        for (ll& x : r) x = 1 + rng() % 5;
        ld e = 0; ll tot = 1;
        for (ll x : r) tot *= x;
        for (ll f = 0; f < tot; f++) {
            vll v(n); ll x = f;
            for (int i = 0; i < n; i++) v[i] = x % r[i] + 1, x /= r[i];
            for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) e += v[i] > v[j];
        }
        assert(fabsl(e / tot - inversoes_esperadas(r)) < 1e-12);
    }
}
