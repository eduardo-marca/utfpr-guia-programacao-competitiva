// Função phi de Euler: quantos 1 <= k <= n têm mdc(k, n) = 1.
// phi(n) = n * prod (1 - 1/p) sobre os primos p que dividem n.

// (1) phi de um número: fatoração por divisão até a raiz. O(sqrt n).
ll phi(ll n) {
    ll r = n;
    for (ll p = 2; p * p <= n; p++)
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            r -= r / p;                         // r *= (1 - 1/p)
        }
    if (n > 1) r -= r / n;                      // sobrou um primo
    return r;
}

// (2) phi de 0..n, num crivo. O(n log log n).
vi crivo_phi(int n) {
    vi f(n + 1);
    iota(all(f), 0);
    for (int p = 2; p <= n; p++)
        if (f[p] == p)                          // p ainda intacto: é primo
            for (int k = p; k <= n; k += p) f[k] -= f[k] / p;
    return f;
}

// (3) a^e mod m para e gigante (dado como string decimal), com
//     mdc(a, m) qualquer: usa a^e = a^(phi(m) + e mod phi(m)) se
//     e >= log2(m) (teorema de Euler generalizado). m <= ~3e9.
ll pot_mod(ll a, ll e, ll m) {
    ll r = 1 % m;
    for (a %= m; e > 0; e >>= 1, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}
ll pot_expoente_grande(ll a, const string& e, ll m) {
    ll ph = phi(m), red = 0;
    bool grande = false;                        // e >= ph ?
    for (char c : e) {
        red = red * 10 + (c - '0');
        if (red >= ph) grande = true, red %= ph;
    }
    return pot_mod(a, grande ? red + ph : red, m);
}
