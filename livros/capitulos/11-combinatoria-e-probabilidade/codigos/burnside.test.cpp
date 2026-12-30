#include "burnside.cpp"
// órbitas por força bruta: menor representante de cada classe
ll orbitas(int n, int k, const vector<vi>& grupo) {
    ll tot = 1;
    for (int i = 0; i < n; i++) tot *= k;
    ll r = 0;
    for (ll c = 0; c < tot; c++) {
        vi cor(n);
        ll x = c;
        for (int i = 0; i < n; i++) cor[i] = x % k, x /= k;
        bool menor = true;
        for (const vi& g : grupo) {
            vi img(n);
            for (int i = 0; i < n; i++) img[g[i]] = cor[i];
            if (img < cor) menor = false;
        }
        r += menor;
    }
    return r;
}
int main() {
    const ll MOD = 1000000007;
    for (int n = 1; n <= 7; n++)
        for (int k = 1; k <= 3; k++) {
            vector<vi> rot, die;
            for (int s = 0; s < n; s++) {
                vi g(n), h(n);
                for (int i = 0; i < n; i++) g[i] = (i + s) % n, h[i] = (s - i + n) % n;
                rot.push_back(g), die.push_back(g), die.push_back(h);
            }
            ll a = orbitas(n, k, rot), b = orbitas(n, k, die);
            assert(burnside(rot, k, MOD) == a && colares(n, k, MOD) == a);
            assert(burnside(die, k, MOD) == b && pulseiras(n, k, MOD) == b);
        }
    // colares grandes contra a soma direta de k^mdc(i, n)
    for (ll n : {12LL, 36LL, 97LL, 1000LL, 9973LL})
        for (ll k : {2LL, 5LL, 1000000LL}) {
            ll s = 0;
            for (ll i = 0; i < n; i++) s = (s + potm(k, gcd(i, n), MOD)) % MOD;
            assert(colares(n, k, MOD) == s * potm(n, MOD - 2, MOD) % MOD);
        }
}
