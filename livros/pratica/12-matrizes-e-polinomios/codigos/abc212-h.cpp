// Nim Counting: soma de potências da convolução XOR. O(2^16 log).
// Cole aqui o convolucao-bits.cpp da apostila.
#include "capitulos/12-matrizes-e-polinomios/codigos/convolucao-bits.cpp"

ll potencia(ll b, ll e) {
    ll r = 1;
    for (; e; e /= 2, b = b * b % MB)
        if (e & 1) r = r * b % MB;
    return r;
}
ll geometrica(ll w, ll n) {             // w + w^2 + ... + w^n
    if (w == 1) return n;
    ll num = w * (potencia(w, n) - 1 + MB) % MB;
    return num * potencia(w - 1 + MB, MB - 2) % MB;
}

int main() {
    ll n, k;
    cin >> n >> k;
    vll a(1 << 16, 0);
    for (int i = 0, x; i < k; i++) cin >> x, a[x] = 1;
    transforma(a, '^', false);
    for (ll& w : a) w = geometrica(w, n);
    transforma(a, '^', true);           // a[x]: posições com XOR igual a x
    cout << (geometrica(k, n) - a[0] + MB) % MB << "\n";
}
