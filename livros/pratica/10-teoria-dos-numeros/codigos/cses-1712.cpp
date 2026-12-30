// CSES 1712 (Exponentiation II): a^(b^c) mod p, p = 1e9+7 primo, com
// 0^0 = 1. Fermat: se p não divide a, a^e = a^(e mod (p-1)); então o
// expoente b^c é calculado módulo p - 1. O caso a = 0 é à parte.
// O(log) por consulta.
ll pot(ll a, ll e, ll m) {              // a^e mod m
    ll r = 1 % m;
    for (a %= m; e > 0; e >>= 1, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll P = 1000000007;
    int n;
    cin >> n;
    while (n--) {
        ll a, b, c;
        cin >> a >> b >> c;
        if (a == 0) {                   // 0^e: 1 se e = 0, senão 0
            bool e_zero = (b == 0 && c > 0);
            cout << (e_zero ? 1 : 0) << '\n';
        } else {
            cout << pot(a, pot(b, c, P - 1), P) << '\n';
        }
    }
}
