// Exponenciação rápida: a^e mod m em O(log e), para e >= 0 e m >= 1.
// Os fatores ficam abaixo de m, então m deve caber em 32 bits (m <= ~3e9)
// para o produto não estourar long long; para m maior, use __int128.

// Recursiva: a^e = (a^(e/2))^2, vezes a se e for ímpar.
ll pot_rec(ll a, ll e, ll m) {
    if (e == 0) return 1 % m;
    ll h = pot_rec(a, e / 2, m);
    h = h * h % m;
    return e % 2 ? h * (a % m) % m : h;
}

// Iterativa: percorre os bits de e; base assume a^1, a^2, a^4, a^8, ...
ll pot(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    for (; e > 0; e >>= 1) {
        if (e & 1) r = r * a % m;   // o bit atual de e está ligado
        a = a * a % m;
    }
    return r;
}
