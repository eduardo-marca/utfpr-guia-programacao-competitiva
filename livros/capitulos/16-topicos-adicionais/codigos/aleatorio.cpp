// Números aleatórios: mt19937_64 com semente do relógio (muda a cada
// execução, então testes "anti-semente fixa" não funcionam).
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rand_int(ll l, ll r) {                       // uniforme em [l, r]
    return uniform_int_distribution<ll>(l, r)(rng);
}
// Embaralhar: shuffle(all(v), rng);

// Quickselect (Las Vegas): k-ésimo menor (k a partir de 0), com pivô
// aleatório. Sempre correto; O(n) esperado. Altera a.
ll quickselect(vll& a, int k) {
    int l = 0, r = sz(a) - 1;
    while (l < r) {
        ll p = a[rand_int(l, r)];
        // separa em três partes: < p, == p, > p
        int i = l, lt = l, gt = r;
        while (i <= gt) {
            if (a[i] < p) swap(a[lt++], a[i++]);
            else if (a[i] > p) swap(a[i], a[gt--]);
            else i++;
        }
        if (k < lt) r = lt - 1;
        else if (k > gt) l = gt + 1;
        else return p;
    }
    return a[l];
}
