// Inclusão-exclusão.

// (1) Quantos x em [1, n] são divisíveis por PELO MENOS um dos a[i]
//     (CSES Prime Multiples). Para cada subconjunto não vazio S, os
//     múltiplos de mmc(S) entram com sinal (-1)^(|S|+1). O(2^k k).
ll divisiveis_por_algum(ll n, const vll& a) {
    int k = sz(a);
    ll total = 0;
    for (int S = 1; S < (1 << k); S++) {
        ll l = 1;
        for (int i = 0; i < k && l <= n; i++)
            if (S >> i & 1) {
                ll g = __gcd(l, a[i]);
                // mmc > n: nenhum múltiplo em [1, n] (evita overflow)
                if ((__int128)l / g * a[i] > n) l = n + 1;
                else l = l / g * a[i];
            }
        ll cnt = n / l;
        total += __builtin_popcount(S) % 2 ? cnt : -cnt;
    }
    return total;
}

// (2) Quantos x em [1, n] são coprimos com m: fatora m e aplica (1)
//     aos primos de m. O(sqrt m + 2^w), w = número de primos (<= 15).
ll coprimos_ate(ll n, ll m) {
    vll primos;
    for (ll p = 2; p * p <= m; p++)
        if (m % p == 0) {
            primos.push_back(p);
            while (m % p == 0) m /= p;
        }
    if (m > 1) primos.push_back(m);
    return n - divisiveis_por_algum(n, primos);
}

// (3) Desarranjos: permutações de n elementos sem ponto fixo, mod P.
//     D(0) = 1, D(1) = 0, D(n) = (n - 1) (D(n-1) + D(n-2)). O(n).
vll desarranjos(int n, ll P) {
    vll d(n + 1, 0);
    d[0] = 1 % P;
    for (int i = 2; i <= n; i++) d[i] = (i - 1) * ((d[i - 1] + d[i - 2]) % P) % P;
    return d;
}

// (4) Funções sobrejetoras de um conjunto de n para um de k elementos:
//     sum_{j=0..k} (-1)^j C(k, j) (k - j)^n. Recebe C(k, j) mod P
//     prontos (por exemplo, do Comb). O(k log n).
ll sobrejetoras(ll n, int k, const vll& binom_k, ll P) {
    ll r = 0;
    for (int j = 0; j <= k; j++) {
        ll b = 1, e = n, x = (k - j) % P;
        for (; e > 0; e >>= 1, x = x * x % P)
            if (e & 1) b = b * x % P;
        ll termo = binom_k[j] * b % P;
        r = (j % 2 ? r - termo + P : r + termo) % P;
    }
    return r;
}
