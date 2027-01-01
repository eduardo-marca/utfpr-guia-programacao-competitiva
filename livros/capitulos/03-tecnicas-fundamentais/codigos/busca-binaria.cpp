// Busca binária.

// (1) Primeiro índice i com a[i] >= x num vetor ORDENADO, ou sz(a) se não
//     houver (o mesmo que lower_bound). O(log n).
int primeiro_maior_igual(const vll& a, ll x) {
    int lo = 0, hi = sz(a);            // a resposta está sempre em [lo, hi]
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] >= x) hi = mid;     // mid serve; pode haver um menor
        else lo = mid + 1;             // mid não serve; a resposta é maior
    }
    return lo;
}

// (2) Busca binária na resposta: menor x em [lo, hi] com ok(x) verdadeiro.
//     Requer ok monótona (falso, ..., falso, verdadeiro, ..., verdadeiro)
//     e ok(hi) verdadeiro. Faz O(log(hi - lo)) chamadas de ok.
template <class F>
ll primeiro_verdadeiro(ll lo, ll hi, F ok) {
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

//     Para o ÚLTIMO x com ok(x) verdadeiro (verdadeiro, ..., falso), com
//     ok(lo) verdadeiro. O meio arredonda para cima, ou o laço não para.
template <class F>
ll ultimo_verdadeiro(ll lo, ll hi, F ok) {
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (ok(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// (3) Versão para reais: menor x em [lo, hi] (aproximado) com ok(x).
//     Número fixo de iterações: cada uma divide o intervalo por 2.
template <class F>
double primeiro_verdadeiro_real(double lo, double hi, F ok) {
    for (int it = 0; it < 100; it++) {
        double mid = (lo + hi) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid;
    }
    return hi;
}

// Exemplo (CSES Factory Machines): a máquina i fabrica um produto a cada
// k[i] segundos, em paralelo. Menor tempo para fabricar t produtos.
ll tempo_minimo(const vll& k, ll t) {
    ll hi = *min_element(all(k)) * t;   // só a máquina mais rápida já basta
    return primeiro_verdadeiro(0, hi, [&](ll T) {
        ll feitos = 0;                  // produtos prontos até o tempo T
        for (ll ki : k)
            if ((feitos += T / ki) >= t) return true;  // evita overflow
        return false;
    });
}
