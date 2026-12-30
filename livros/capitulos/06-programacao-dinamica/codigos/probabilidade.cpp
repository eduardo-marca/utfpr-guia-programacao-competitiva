// DP com probabilidade e esperança.

// (1) Distribuição da soma de n dados honestos de 6 faces:
//     p[s] = probabilidade de a soma ser s. O(36 n^2) no total.
vector<ld> soma_dados(int n) {
    vector<ld> p(6 * n + 1, 0);
    p[0] = 1;
    for (int k = 1; k <= n; k++) {                  // depois de k dados
        vector<ld> q(6 * n + 1, 0);
        for (int s = 0; s <= 6 * (k - 1); s++)
            if (p[s] > 0)
                for (int f = 1; f <= 6; f++) q[s + f] += p[s] / 6;
        p = q;
    }
    return p;
}

// (2) Colecionador de figurinhas: número esperado de sorteios (com
//     reposição, uniformes) até ver todos os n tipos. Com i tipos já
//     vistos, cada sorteio é novo com prob. (n - i)/n, então leva em média
//     n/(n - i) sorteios: E[i] = n/(n - i) + E[i + 1], E[n] = 0.
ld colecionador(int n) {
    ld e = 0;
    for (int i = n - 1; i >= 0; i--) e += (ld)n / (n - i);
    return e;
}

// (3) Esperança módulo primo P (resposta p/q mod P): passeio num caminho
//     0..n. Em cada passo, de v < n vai para v+1 com prob. a/b e fica em v
//     com prob. 1 - a/b. E[v] = 1 + (a/b) E[v+1] + (1 - a/b) E[v]
//     => E[v] = b/a + E[v+1]. Devolve E[0] mod P. O(n + log P).
ll passos_esperados(int n, ll a, ll b, ll P) {
    auto pot = [&](ll x, ll e) {
        ll r = 1;
        for (x %= P; e > 0; e >>= 1, x = x * x % P)
            if (e & 1) r = r * x % P;
        return r;
    };
    ll passo = b % P * pot(a, P - 2) % P;           // b/a mod P
    return passo * n % P;
}
