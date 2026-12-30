// SBC 2023 K (k pra Mais, k pra Menos): coeficientes de
// t(x + k) + p(x - k) módulo 998244353. O(n log n).
// Cole aqui a NTT da apostila (ntt.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/ntt.cpp"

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
