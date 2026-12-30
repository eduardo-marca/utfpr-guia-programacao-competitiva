// Segment tree iterativa (de baixo para cima), genérica.
// T: tipo do nó; f: operação ASSOCIATIVA; neutro: elemento neutro de f.
// Índices a partir de 0; query no intervalo semiaberto [l, r).
// update e query em O(log n), com constante menor que a recursiva.
// Exemplo: SegIt<ll> s(n, LLONG_MAX, [](ll a, ll b) { return min(a, b); });
template <class T>
struct SegIt {
    int n;
    T neutro;
    function<T(T, T)> f;
    vector<T> t;              // folhas em t[n..2n-1]; nó i tem filhos 2i, 2i+1
    SegIt(int n, T neutro, function<T(T, T)> f)
        : n(n), neutro(neutro), f(f), t(2 * n, neutro) {}
    void build() {            // depois de preencher t[n + i] = a[i]
        for (int i = n - 1; i > 0; i--) t[i] = f(t[2 * i], t[2 * i + 1]);
    }
    void update(int i, T v) { // a[i] = v
        for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = f(t[i & ~1], t[i | 1]);
    }
    T query(int l, int r) {   // f(a[l], ..., a[r-1]), respeitando a ordem
        T esq = neutro, dir = neutro;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) esq = f(esq, t[l++]);
            if (r & 1) dir = f(t[--r], dir);
        }
        return f(esq, dir);
    }
};
