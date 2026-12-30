// Lema de Burnside: número de classes de colorações (órbitas) = média,
// sobre as simetrias g do grupo, das colorações que g deixa fixas. Com
// k cores, g fixa k^(ciclos de g) colorações. Respostas módulo um
// primo mod que não divide o tamanho do grupo.
ll potm(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    for (b %= mod; e > 0; e >>= 1, b = b * b % mod)
        if (e & 1) r = r * b % mod;
    return r;
}
// (1) Grupo dado como lista de permutações de 0..n-1. O(|G| n).
ll burnside(const vector<vi>& grupo, ll k, ll mod) {
    ll s = 0;
    for (const vi& g : grupo) {
        int n = sz(g), c = 0;
        vector<bool> vis(n, false);
        for (int i = 0; i < n; i++)
            if (!vis[i]) {
                c++;
                for (int j = i; !vis[j]; j = g[j]) vis[j] = true;
            }
        s = (s + potm(k, c, mod)) % mod;
    }
    return s * potm(sz(grupo), mod - 2, mod) % mod;
}
// (2) Colares: n contas em círculo, k cores, a menos de rotação.
//     A rotação de i posições tem mdc(i, n) ciclos; agrupando por
//     d = n / mdc: (1/n) soma_{d | n} phi(d) k^(n/d). O(sqrt n log n).
ll colares(ll n, ll k, ll mod) {
    vll pr;                                 // primos de n
    ll x = n;
    for (ll p = 2; p * p <= x; p++)
        if (x % p == 0) {
            pr.push_back(p);
            while (x % p == 0) x /= p;
        }
    if (x > 1) pr.push_back(x);
    ll s = 0;
    auto termo = [&](ll e) {                // e | n: phi(e) k^(n/e)
        ll ph = e;
        for (ll p : pr)
            if (e % p == 0) ph = ph / p * (p - 1);
        s = (s + ph % mod * potm(k, n / e, mod)) % mod;
    };
    for (ll d = 1; d * d <= n; d++)
        if (n % d == 0) {
            termo(d);
            if (d * d != n) termo(n / d);
        }
    return s * potm(n % mod, mod - 2, mod) % mod;
}
// (3) Pulseiras: colares que também podem ser virados (rotações e
//     reflexões, grupo diedral com 2n elementos).
ll pulseiras(ll n, ll k, ll mod) {
    ll r = colares(n, k, mod) * (n % mod) % mod;   // soma das rotações
    if (n % 2) r = (r + n % mod * potm(k, (n + 1) / 2, mod)) % mod;
    else r = (r + (n / 2) % mod * ((potm(k, n / 2 + 1, mod) +
                                    potm(k, n / 2, mod)) % mod)) % mod;
    return r * potm(2 * n % mod, mod - 2, mod) % mod;
}
