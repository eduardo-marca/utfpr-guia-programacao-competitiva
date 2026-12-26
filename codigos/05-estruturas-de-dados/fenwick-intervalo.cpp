// Fenwick com atualização E consulta em intervalo, usando duas BITs.
// Somar v em a[l..r] faz a soma de prefixo p(i) = a[0] + ... + a[i-1]
// variar como uma função linear de i; b1 e b2 guardam os coeficientes:
// p(i) = soma1(i) * i - soma2(i). Índices a partir de 0; O(log n).
struct FenwickIntervalo {
    int n;
    vll b1, b2;
    FenwickIntervalo(int n) : n(n), b1(n + 2, 0), b2(n + 2, 0) {}
    void add_(vll& b, int i, ll v) {
        for (i++; i <= n + 1; i += i & -i) b[i] += v;
    }
    ll soma_(vll& b, int i) {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += b[i];
        return s;
    }
    void add(int l, int r, ll v) {      // a[l..r] += v
        add_(b1, l, v), add_(b1, r + 1, -v);
        add_(b2, l, v * l), add_(b2, r + 1, -v * (r + 1));
    }
    ll soma(int i) {                    // a[0] + ... + a[i-1]
        return soma_(b1, i) * i - soma_(b2, i);
    }
    ll soma(int l, int r) { return soma(r + 1) - soma(l); }
};
