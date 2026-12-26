// Grafos funcionais: cada vértice v tem um único sucessor f[v].

// (1) Ciclo a partir de x0 (Floyd, "tartaruga e lebre"): devolve
//     {mu, lambda}: x0 entra no ciclo após mu passos e o ciclo tem
//     tamanho lambda. O(mu + lambda) tempo, O(1) memória.
pii floyd_ciclo(const vi& f, int x0) {
    int a = f[x0], b = f[f[x0]];                // tartaruga e lebre
    while (a != b) a = f[a], b = f[f[b]];
    int mu = 0;
    a = x0;
    while (a != b) a = f[a], b = f[b], mu++;    // encontro na entrada
    int lambda = 1;
    b = f[a];
    while (a != b) b = f[b], lambda++;
    return {mu, lambda};
}

// (2) Binary lifting: k-ésimo sucessor em O(log k), após O(n log K) de
//     pré-processamento. up[j][v] = sucessor 2^j de v.
struct Lifting {
    int LOG;
    vector<vi> up;
    Lifting(const vi& f, ll maxk) : LOG(1) {
        while ((1LL << LOG) <= maxk) LOG++;
        up.assign(LOG, f);
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < sz(f); v++)
                up[j][v] = up[j - 1][up[j - 1][v]];
    }
    int kth(int v, ll k) {                      // k <= maxk
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }
};
