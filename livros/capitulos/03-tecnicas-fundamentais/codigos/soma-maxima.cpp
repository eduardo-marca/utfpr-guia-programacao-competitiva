// Soma máxima de um subvetor não vazio: três soluções para o mesmo problema.
// a precisa ter pelo menos um elemento.
ll soma_maxima_cubica(const vll& a) {      // O(n^3): testa cada [i, j]
    int n = sz(a);
    ll melhor = LLONG_MIN;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            ll s = 0;
            for (int k = i; k <= j; k++) s += a[k];
            melhor = max(melhor, s);
        }
    return melhor;
}

ll soma_maxima_quadratica(const vll& a) {  // O(n^2): reaproveita a soma
    int n = sz(a);
    ll melhor = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        ll s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];                     // s = a[i] + ... + a[j]
            melhor = max(melhor, s);
        }
    }
    return melhor;
}

ll kadane(const vll& a) {                  // O(n): algoritmo de Kadane
    ll melhor = a[0], atual = 0;
    for (ll x : a) {
        atual = max(x, atual + x);         // melhor soma que TERMINA aqui
        melhor = max(melhor, atual);
    }
    return melhor;
}
