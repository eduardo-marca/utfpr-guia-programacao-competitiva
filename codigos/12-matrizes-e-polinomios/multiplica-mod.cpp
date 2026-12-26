#include "ntt.cpp"
// Multiplicação de polinômios módulo um m qualquer (até ~1e9, mesmo
// não primo): três NTTs com primos diferentes e o teorema chinês do
// resto (Garner). Cada coeficiente exato é < n m^2 < 10^24, menor que
// o produto dos três primos (~7,8e25). O(n log n), 9 NTTs.
vll multiplica_qualquer(const vll& a, const vll& b, ll m) {
    const ll P1 = 998244353, P2 = 167772161, P3 = 469762049;  // G = 3
    vll r1 = multiplica_mod<P1, 3>(a, b), r2 = multiplica_mod<P2, 3>(a, b),
        r3 = multiplica_mod<P3, 3>(a, b);
    ll i12 = potp<P2>(P1, P2 - 2), i123 = potp<P3>(P1 * P2 % P3, P3 - 2);
    vll r(sz(r1));
    for (int i = 0; i < sz(r); i++) {
        // x = r1 + P1 t1 + P1 P2 t2, com 0 <= t1 < P2 e 0 <= t2 < P3
        ll t1 = (r2[i] - r1[i] % P2 + P2) % P2 * i12 % P2;
        ll y = (r1[i] + P1 * t1) % P3;         // x até aqui, módulo P3
        ll t2 = (r3[i] - y + P3) % P3 * i123 % P3;
        r[i] = (r1[i] % m + P1 % m * t1 % m + P1 % m * (P2 % m) % m * t2) % m;
    }
    return r;
}
