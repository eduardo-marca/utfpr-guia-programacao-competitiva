// Mediana: o ponto x que minimiza a soma dos |x - a[i]|.

// (1) Menor soma de distâncias de um ponto a todos os a[i]. O(n) em média.
pair<ll, ll> melhor_encontro(vll a) {          // {ponto, soma}
    int m = (sz(a) - 1) / 2;                   // mediana inferior
    nth_element(a.begin(), a.begin() + m, a.end());
    ll x = a[m], s = 0;
    for (ll v : a) s += llabs(v - x);
    return {x, s};
}

// (2) Com pesos w[i] > 0: minimiza a soma de w[i] * |x - a[i]|. É o
//     primeiro valor em que o peso acumulado chega à metade. O(n log n).
ll mediana_ponderada(vector<pll> p) {          // pares {a[i], w[i]}
    sort(all(p));
    ll total = 0, acc = 0;
    for (auto [a, w] : p) total += w;
    for (auto [a, w] : p)
        if (2 * (acc += w) >= total) return a;
    return -1;                                 // só se p for vazio
}

// (3) Consultas "menor soma para juntar a[l..r)", com a ORDENADO: O(1)
//     cada, com somas de prefixo.
struct SomaDistancias {
    vll a, s;
    SomaDistancias(const vll& a) : a(a), s(sz(a) + 1, 0) {
        for (int i = 0; i < sz(a); i++) s[i + 1] = s[i] + a[i];
    }
    ll custo(int l, int r) {                   // l < r
        int m = (l + r) / 2;
        return (s[r] - s[m]) - (s[m] - s[l]) - (r - l) % 2 * a[m];
    }
};
