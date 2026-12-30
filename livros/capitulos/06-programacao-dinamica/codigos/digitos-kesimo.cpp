// k-ésimo (k >= 1) inteiro >= 0 com a propriedade de conta(x), por busca
// binária: o menor x com conta(x) >= k. Requer a DP em dígitos
// (digitos.cpp). O(log(hi) * custo de conta).
#include "digitos.cpp"
ll kesimo(ll k, ll hi = (ll)2e18) {
    ll lo = 0;                               // resposta em [lo, hi]
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (conta(mid) >= k) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
