// n-ésimo termo de f(n) = c[0] f(n-1) + ... + c[k-1] f(n-k), dados os
// iniciais f0 = f(0..k-1), pelo polinômio característico. O(k^2 log n).
// Só usa + e *: T pode ser inteiro com QUALQUER módulo, polinômio, ...
// T() deve ser o zero, e um, o neutro da multiplicação.

// (a * b) mod (x^k - c[0] x^(k-1) - ... - c[k-1]); a e b com k termos.
template <class T>
vector<T> mult_carac(const vector<T>& a, const vector<T>& b,
                     const vector<T>& c) {
    int k = sz(c);
    vector<T> r(2 * k - 1);
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++) r[i + j] = r[i + j] + a[i] * b[j];
    for (int i = 2 * k - 2; i >= k; i--)         // x^i = soma c[j] x^(i-1-j)
        for (int j = 0; j < k; j++)
            r[i - 1 - j] = r[i - 1 - j] + r[i] * c[j];
    r.resize(k);
    return r;
}

template <class T>
T termo(const vector<T>& c, const vector<T>& f0, ll n, T um) {
    int k = sz(c);
    vector<T> r(k);                              // r = x^(bits altos de n)
    r[0] = um;
    for (int b = 62; b >= 0; b--) {
        if (n >> b) r = mult_carac(r, r, c);
        if (n >> b & 1) {                        // multiplica por x
            T topo = r[k - 1];
            for (int i = k - 1; i > 0; i--)
                r[i] = r[i - 1] + topo * c[k - 1 - i];
            r[0] = topo * c[k - 1];
        }
    }
    T s = T();
    for (int i = 0; i < k; i++) s = s + r[i] * f0[i];
    return s;
}
