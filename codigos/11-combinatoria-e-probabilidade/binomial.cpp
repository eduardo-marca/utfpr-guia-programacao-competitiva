// Coeficientes binomiais módulo um primo P, com fatoriais e fatoriais
// inversos pré-calculados até N. Pré-cálculo O(N + log P); consulta O(1).
// Comb c(1000000); c.C(n, k); c.A(n, k) = n! / (n-k)!.
const ll P = 1000000007;

struct Comb {
    vll fat, ifat;
    static ll pot(ll a, ll e) {
        ll r = 1;
        for (a %= P; e > 0; e >>= 1, a = a * a % P)
            if (e & 1) r = r * a % P;
        return r;
    }
    Comb(int n) : fat(n + 1), ifat(n + 1) {
        fat[0] = 1;
        for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % P;
        ifat[n] = pot(fat[n], P - 2);            // um único inverso...
        for (int i = n; i > 0; i--) ifat[i - 1] = ifat[i] * i % P;  // ...e volta
    }
    ll C(int n, int k) const {                   // n escolhe k (0 fora do domínio)
        if (k < 0 || k > n || n < 0) return 0;
        return fat[n] * ifat[k] % P * ifat[n - k] % P;
    }
    ll A(int n, int k) const {                   // arranjos: n! / (n-k)!
        if (k < 0 || k > n) return 0;
        return fat[n] * ifat[n - k] % P;
    }
    // Multinomial: n! / (k1! k2! ... ), com n = soma dos k.
    ll multinomial(const vi& ks) const {
        ll r = 1;
        int n = 0;
        for (int k : ks) r = r * ifat[k] % P, n += k;
        return r * fat[n] % P;
    }
    // Stars and bars: soluções de x1 + ... + xk = n com xi >= 0.
    ll estrelas(int n, int k) const { return k == 0 ? (n == 0) : C(n + k - 1, k - 1); }
};

// Caminhos monótonos (direita/baixo) de (0,0) a (n-1,m-1) numa grade
// evitando as células bloqueadas b. DP sobre os bloqueios: O(k^2).
// c deve ter tamanho >= n + m.
ll caminhos_grade(int n, int m, vector<pii> b, const Comb& c) {
    sort(all(b));                       // ordem em que podem aparecer no caminho
    b.push_back({n - 1, m - 1});
    int k = sz(b);
    vll f(k);                           // f[i]: caminhos até b[i] sem bloqueio antes
    for (int i = 0; i < k; i++) {
        auto [x, y] = b[i];
        f[i] = c.C(x + y, x);
        for (int j = 0; j < i; j++) {
            auto [u, v] = b[j];
            if (u <= x && v <= y)
                f[i] = (f[i] - f[j] * c.C(x - u + y - v, x - u)) % P;
        }
        f[i] = (f[i] + P) % P;
    }
    return f[k - 1];
}
