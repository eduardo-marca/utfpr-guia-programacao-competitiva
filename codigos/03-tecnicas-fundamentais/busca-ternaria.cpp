// Busca ternária: máximo de uma função UNIMODAL f em [lo, hi]
// (estritamente crescente e depois estritamente decrescente).
// Para o mínimo de uma função que desce e depois sobe, use -f.

// (1) Reais: cada iteração descarta 1/3 do intervalo. Devolve o ponto x.
template <class F>
double ternaria_real(double lo, double hi, F f) {
    for (int it = 0; it < 200; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1;    // o máximo não está em [lo, m1)
        else hi = m2;                  // o máximo não está em (m2, hi]
    }
    return (lo + hi) / 2;
}

// (2) Inteiros: reduz até sobrarem 3 candidatos e testa todos.
template <class F>
ll ternaria_inteira(ll lo, ll hi, F f) {
    while (hi - lo > 2) {
        ll m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1 + 1;
        else hi = m2;
    }
    ll melhor = lo;
    for (ll x = lo + 1; x <= hi; x++)
        if (f(x) > f(melhor)) melhor = x;
    return melhor;
}
