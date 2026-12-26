// Teorema chinês do resto: resolve x = a1 (mod m1), x = a2 (mod m2) com
// módulos quaisquer (não precisam ser coprimos). Devolve {x, mmc} com
// 0 <= x < mmc, ou {-1, -1} se não há solução. O(log). Usa __int128:
// o mmc precisa caber em long long. Requer o Euclides estendido.
#include "euclides-estendido.cpp"

pair<ll, ll> crt(ll a1, ll m1, ll a2, ll m2) {
    ll p, q, g = ext_gcd(m1, m2, p, q);         // m1*p + m2*q = g
    if ((a2 - a1) % g != 0) return {-1, -1};
    ll mmc = m1 / g * m2;
    // x = a1 + m1 * k, com m1*k = a2 - a1 (mod m2) => k = p*(a2-a1)/g
    __int128 k = (__int128)p * ((a2 - a1) / g) % (m2 / g);
    __int128 x = (a1 + (__int128)m1 * k) % mmc;
    if (x < 0) x += mmc;
    return {(ll)x, mmc};
}

// Sistema com várias congruências x = a[i] (mod m[i]).
pair<ll, ll> crt(const vll& a, const vll& m) {
    pair<ll, ll> r = {0, 1};                    // x = 0 (mod 1)
    for (int i = 0; i < sz(a); i++) {
        r = crt(r.first, r.second, ((a[i] % m[i]) + m[i]) % m[i], m[i]);
        if (r.first == -1) break;
    }
    return r;
}
