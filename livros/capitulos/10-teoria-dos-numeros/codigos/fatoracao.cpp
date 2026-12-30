// Fatoração e divisores.

// (1) Fatoração por divisão até sqrt(n): pares {primo, expoente}.
//     O(sqrt n). n >= 1.
vector<pair<ll, int>> fatora(ll n) {
    vector<pair<ll, int>> f;
    for (ll d = 2; d * d <= n; d++)
        if (n % d == 0) {
            int e = 0;
            while (n % d == 0) n /= d, e++;
            f.push_back({d, e});
        }
    if (n > 1) f.push_back({n, 1});         // sobrou um primo > sqrt(n)
    return f;
}

// (2) Fatoração com o menor fator primo (spf do crivo linear), para
//     x <= tamanho do crivo. O(log x).
vector<pair<ll, int>> fatora_spf(int x, const vi& spf) {
    vector<pair<ll, int>> f;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) x /= p, e++;
        f.push_back({p, e});
    }
    return f;
}

// (3) Número e soma dos divisores a partir da fatoração:
//     d(n) = prod (e + 1),  s(n) = prod (p^(e+1) - 1) / (p - 1).
ll num_divisores(const vector<pair<ll, int>>& f) {
    ll r = 1;
    for (auto [p, e] : f) r *= e + 1;
    return r;
}
ll soma_divisores(const vector<pair<ll, int>>& f) {
    ll r = 1;
    for (auto [p, e] : f) {
        ll termo = 1, pk = 1;               // 1 + p + ... + p^e
        for (int i = 0; i < e; i++) pk *= p, termo += pk;
        r *= termo;
    }
    return r;
}

// (4) Todos os divisores de n, em ordem crescente. O(sqrt n).
vll divisores(ll n) {
    vll peq, gr;
    for (ll d = 1; d * d <= n; d++)
        if (n % d == 0) {
            peq.push_back(d);
            if (d != n / d) gr.push_back(n / d);
        }
    peq.insert(peq.end(), gr.rbegin(), gr.rend());
    return peq;
}
