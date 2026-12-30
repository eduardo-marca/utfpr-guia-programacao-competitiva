// Meet in the middle: quantos subconjuntos de a têm soma exatamente x.
// Para n <= 40: O(2^(n/2) * n) em vez de O(2^n).

// Somas de todos os subconjuntos de a[l..r), em ordem crescente.
// Gera de forma incremental: cada novo elemento duplica a lista, e as
// duas metades são intercaladas com merge (sem precisar de sort).
vll somas_subconjuntos(const vll& a, int l, int r) {
    vll s = {0};
    for (int i = l; i < r; i++) {
        vll com(sz(s));
        for (int k = 0; k < sz(s); k++) com[k] = s[k] + a[i];
        vll junto(2 * sz(s));
        merge(all(s), all(com), junto.begin());
        s.swap(junto);
    }
    return s;
}

ll contar_subconjuntos_soma(const vll& a, ll x) {
    int n = sz(a), h = n / 2;
    vll esq = somas_subconjuntos(a, 0, h), dir = somas_subconjuntos(a, h, n);
    // Para cada soma s da esquerda, conta as somas x - s da direita.
    // esq crescente => x - s decrescente: um ponteiro j percorre dir de
    // trás para a frente uma única vez.
    ll total = 0;
    int j = sz(dir) - 1;
    for (int i = 0; i < sz(esq);) {
        ll alvo = x - esq[i];
        while (j >= 0 && dir[j] > alvo) j--;
        int k = j;
        while (k >= 0 && dir[k] == alvo) k--;
        int iguais_dir = j - k, i0 = i;
        while (i < sz(esq) && esq[i] == esq[i0]) i++;  // repetidos à esquerda
        total += (ll)(i - i0) * iguais_dir;
        j = k;
    }
    return total;
}
