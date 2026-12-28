#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

// Maior r com r * r <= x (x até 10^27, por isso __int128).
ll raiz(__int128 x) {
    ll r = sqrtl((long double)x);
    while ((__int128)r * r > x) r--;             // corrige o erro de
    while ((__int128)(r + 1) * (r + 1) <= x) r++;  // arredondamento
    return r;
}

// Soma de i = 1 até n, módulo MOD.
ll triangular(ll n) { return n * (n + 1) / 2 % MOD; }

// Soma de floor(i * sqrt(a)) para i = 1..n, módulo MOD.
ll resolve(ll n, ll a) {
    const ll ra = raiz(a);
    if (ra * ra == a) return ra * triangular(n) % MOD;

    // Inclinação atual: x = (sqrt(a) + p) / q, com q > 0 e q | a - p^2.
    ll p = 0, q = 1, resp = 0, sinal = 1;
    while (n > 0) {
        // 1) Tira a parte inteira k da inclinação.
        ll k = (ra + p) / q;
        p -= k * q;
        resp += sinal * (k % MOD * triangular(n) % MOD);

        // 2) Agora 0 < x < 1: troca os eixos.
        ll m = (raiz((__int128)n * n * a) + n * p) / q;  // floor(n * x)
        resp += sinal * (n * m % MOD);
        sinal = -sinal;
        n = m;

        // 1 / x = (sqrt(a) - p) / ((a - p^2) / q)
        q = (a - p * p) / q;
        p = -p;
    }
    return (resp % MOD + MOD) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        ll n, a;
        cin >> n >> a;
        cout << resolve(n, a) << '\n';
    }
}
