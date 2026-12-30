#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// SBC 2023 K (k pra Mais, k pra Menos): coeficientes de
// t(x + k) + p(x - k) módulo 998244353. O(n log n).

// NTT (transformada numérica): a FFT módulo um primo p = c * 2^k + 1,
// em que existem raízes 2^k-ésimas da unidade. Contas exatas.
// multiplica_mod<P, G>(a, b): produto módulo P, com G raiz primitiva
// de P. Padrão: P = 998244353 = 119 * 2^23 + 1, G = 3 (tamanho do
// resultado até 2^23). O(n log n).
template <ll P> ll potp(ll b, ll e) {
    ll r = 1;
    for (b %= P; e > 0; e >>= 1, b = b * b % P)
        if (e & 1) r = r * b % P;
    return r;
}
template <ll P, ll G> void ntt(vll& a, bool inv) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll wl = potp<P>(G, (P - 1) / len);     // raiz len-ésima da unidade
        if (inv) wl = potp<P>(wl, P - 2);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < len / 2; j++, w = w * wl % P) {
                ll u = a[i + j], v = a[i + j + len / 2] * w % P;
                a[i + j] = u + v < P ? u + v : u + v - P;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + P;
            }
        }
    }
    if (inv) {
        ll ni = potp<P>(n, P - 2);
        for (ll& x : a) x = x * ni % P;
    }
}
template <ll P = 998244353, ll G = 3>
vll multiplica_mod(vll a, vll b) {
    if (a.empty() || b.empty()) return {};
    for (ll& x : a) x = (x % P + P) % P;       // a NTT exige [0, P)
    for (ll& x : b) x = (x % P + P) % P;
    int m = sz(a) + sz(b) - 1, n = 1;
    while (n < m) n <<= 1;
    a.resize(n), b.resize(n);
    ntt<P, G>(a, false), ntt<P, G>(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % P;
    ntt<P, G>(a, true);
    a.resize(m);
    return a;
}

// Coeficientes de a(x + k), pelo binômio de Newton
vll desloca(const vll& a, ll k) {
    const ll P = 998244353;
    int n = sz(a);
    vll fat(n, 1), inv(n, 1);
    for (int i = 1; i < n; i++) fat[i] = fat[i - 1] * i % P;
    inv[n - 1] = potp<P>(fat[n - 1], P - 2);
    for (int i = n - 1; i > 0; i--) inv[i - 1] = inv[i] * i % P;
    vll f(n), g(n);
    k = (k % P + P) % P;
    ll pot = 1;
    for (int i = 0; i < n; i++, pot = pot * k % P) {
        f[n - 1 - i] = a[i] * fat[i] % P;    // invertido: vira convolução
        g[i] = pot * inv[i] % P;
    }
    vll h = multiplica_mod(f, g), r(n);
    for (int i = 0; i < n; i++) r[i] = h[n - 1 - i] * inv[i] % P;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    vll t(n + 1), p(n + 1);
    for (ll& x : t) cin >> x;
    for (ll& x : p) cin >> x;
    t = desloca(t, k), p = desloca(p, -k);
    for (int i = 0; i <= n; i++)
        cout << (t[i] + p[i]) % 998244353 << " \n"[i == n];
}
