// Busca completa: dois problemas resolvidos testando todas as escolhas.

// (1) Divide os pesos p em dois grupos com a menor diferença entre as
//     somas. Cada máscara m é uma escolha do grupo 1. O(2^n * n), n <= 20.
ll menor_diferenca(const vll& p) {
    int n = sz(p);
    ll total = accumulate(all(p), 0LL), melhor = total;
    for (int m = 0; m < (1 << n); m++) {
        ll s = 0;                          // soma do grupo 1
        for (int i = 0; i < n; i++)
            if (m >> i & 1) s += p[i];
        melhor = min(melhor, llabs(total - 2 * s));
    }
    return melhor;
}

//     A mesma busca com recursão: o item i vai para o grupo 1 (soma s1) ou
//     para o grupo 2 (soma s2). Uso: menor_diferenca_rec(p, 0, 0, 0). O(2^n).
ll menor_diferenca_rec(const vll& p, int i, ll s1, ll s2) {
    if (i == sz(p)) return llabs(s1 - s2);           // todos decididos
    return min(menor_diferenca_rec(p, i + 1, s1 + p[i], s2),
               menor_diferenca_rec(p, i + 1, s1, s2 + p[i]));
}

// (2) Menor passeio que visita todos os lugares uma vez, em qualquer
//     ordem; d[i][j] é a distância de i a j. O(n! * n), n <= 10.
ll menor_passeio(const vector<vll>& d) {
    int n = sz(d);
    vi ordem(n);
    iota(all(ordem), 0);                   // primeira permutação
    ll melhor = LLONG_MAX;
    do {
        ll s = 0;
        for (int i = 0; i + 1 < n; i++) s += d[ordem[i]][ordem[i + 1]];
        melhor = min(melhor, s);
    } while (next_permutation(all(ordem)));
    return melhor;
}
