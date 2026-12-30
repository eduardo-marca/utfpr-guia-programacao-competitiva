// Matrizes quadradas módulo MODM: produto O(n^3), potência O(n^3 log e).
const ll MODM = 1000000007;
using Mat = vector<vll>;

Mat identidade(int n) {
    Mat I(n, vll(n, 0));
    for (int i = 0; i < n; i++) I[i][i] = 1;
    return I;
}
Mat mult(const Mat& A, const Mat& B) {
    int n = sz(A), m = sz(B[0]), k = sz(B);
    Mat C(n, vll(m, 0));
    for (int i = 0; i < n; i++)
        for (int l = 0; l < k; l++) {           // ordem i-l-j: acesso contíguo
            if (A[i][l] == 0) continue;
            for (int j = 0; j < m; j++)
                C[i][j] = (C[i][j] + A[i][l] * B[l][j]) % MODM;
        }
    return C;
}
Mat pot(Mat A, ll e) {
    Mat R = identidade(sz(A));
    for (; e > 0; e >>= 1, A = mult(A, A))
        if (e & 1) R = mult(R, A);
    return R;
}

// Recorrência linear f(n) = c[0] f(n-1) + ... + c[k-1] f(n-k), dados
// f(0..k-1). Devolve f(n) mod MODM. O(k^3 log n).
ll recorrencia(const vll& c, const vll& f0, ll n) {
    int k = sz(c);
    if (n < k) return f0[n] % MODM;
    Mat T(k, vll(k, 0));                        // matriz companheira
    for (int j = 0; j < k; j++) T[0][j] = (c[j] % MODM + MODM) % MODM;
    for (int i = 1; i < k; i++) T[i][i - 1] = 1;
    Mat P = pot(T, n - k + 1);
    ll r = 0;                                   // estado (f(k-1), ..., f(0))
    for (int j = 0; j < k; j++) r = (r + P[0][j] * (f0[k - 1 - j] % MODM)) % MODM;
    return r;
}

// Produto (min, +): C[i][j] = min_l A[i][l] + B[l][j]. Com a matriz de
// pesos (INF onde não há aresta), a potência k dá o menor peso de um
// passeio com exatamente k arestas (CSES Graph Paths II). Use a mesma
// exponenciação rápida, com identidade 0 na diagonal e INF fora.
const ll INFM = LLONG_MAX / 4;
Mat mult_minplus(const Mat& A, const Mat& B) {
    int n = sz(A), m = sz(B[0]), k = sz(B);
    Mat C(n, vll(m, INFM));
    for (int i = 0; i < n; i++)
        for (int l = 0; l < k; l++) {
            if (A[i][l] >= INFM) continue;
            for (int j = 0; j < m; j++)
                C[i][j] = min(C[i][j], A[i][l] + B[l][j]);
        }
    return C;
}
