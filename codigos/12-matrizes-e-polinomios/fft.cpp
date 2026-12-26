// FFT (transformada rápida de Fourier) com complexos.
// multiplica(a, b): coeficientes do produto dos polinômios a e b
// (a[i] é o coeficiente de x^i), em O(n log n). Exato enquanto os
// coeficientes do resultado ficarem abaixo de ~1e15 (arredondamento).
using cd = complex<double>;
void fft(vector<cd>& a, bool inv) {
    int n = sz(a);                       // potência de 2
    for (int i = 1, j = 0; i < n; i++) { // permutação por inversão de bits
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    vector<cd> w(max(1, n / 2));         // raízes n-ésimas da unidade
    for (int j = 0; j < n / 2; j++) {
        long double ang = 2 * acosl(-1) * j / n;
        w[j] = cd(cosl(ang), inv ? -sinl(ang) : sinl(ang));
    }
    for (int len = 2; len <= n; len <<= 1)   // borboletas
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i + j], v = a[i + j + len / 2] * w[n / len * j];
                a[i + j] = u + v, a[i + j + len / 2] = u - v;
            }
    if (inv)
        for (cd& x : a) x /= n;
}
vll multiplica(const vll& a, const vll& b) {
    if (a.empty() || b.empty()) return {};
    int n = 1;
    while (n < sz(a) + sz(b) - 1) n <<= 1;
    vector<cd> fa(all(a)), fb(all(b));
    fa.resize(n), fb.resize(n);
    fft(fa, false), fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];  // convolução vira produto
    fft(fa, true);
    vll r(sz(a) + sz(b) - 1);
    for (int i = 0; i < sz(r); i++) r[i] = llround(fa[i].real());
    return r;
}
