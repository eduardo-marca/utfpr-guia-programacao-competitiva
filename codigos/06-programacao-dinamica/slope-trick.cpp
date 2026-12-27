// Slope trick: guarda uma função convexa f, linear por partes, pelos pontos
// em que a inclinação muda de 1: L à esquerda do mínimo, R à direita.
//   f(x) = minimo + soma max(0, l - x) + soma max(0, x - r)
// Os pontos de mínimo são o intervalo [esq(), dir()]. Começa com f = 0.
// Cada operação O(log n); limpar uma pilha é O(1) amortizado.
struct SlopeTrick {
    static constexpr ll INF = 4e18;
    ll minimo = 0, somaL = 0, somaR = 0;  // somaL, somaR: deslocamentos
    priority_queue<ll> L;
    priority_queue<ll, vll, greater<ll>> R;

    ll esq() { return L.empty() ? -INF : L.top() + somaL; }
    ll dir() { return R.empty() ? INF : R.top() + somaR; }
    void rampa_dir(ll a) {                // f(x) += max(0, x - a)
        minimo += max(0LL, esq() - a);
        L.push(a - somaL);
        R.push(L.top() + somaL - somaR), L.pop();
    }
    void rampa_esq(ll a) {                // f(x) += max(0, a - x)
        minimo += max(0LL, a - dir());
        R.push(a - somaR);
        L.push(R.top() + somaR - somaL), R.pop();
    }
    void modulo(ll a) { rampa_dir(a), rampa_esq(a); }  // f(x) += |x - a|
    void min_prefixo() { R = {}; }        // f(x) <- min f(y), y <= x
    void min_sufixo() { L = {}; }         // f(x) <- min f(y), y >= x
    void desliza(ll a, ll b) {            // f(x) <- min f(x - d), a <= d <= b
        somaL += a, somaR += b;
    }
};

// Menor soma de |a[i] - b[i]| com b não decrescente, e um b que a atinge.
pair<ll, vll> nao_decrescente(const vll& a) {
    SlopeTrick f;
    vll b(sz(a));
    for (int i = 0; i < sz(a); i++) {
        f.modulo(a[i]);
        f.min_prefixo();                  // b[i+1] >= b[i]
        b[i] = f.esq();                   // melhor b[i], sem ver o futuro
    }
    for (int i = sz(a) - 2; i >= 0; i--) b[i] = min(b[i], b[i + 1]);
    return {f.minimo, b};
}
