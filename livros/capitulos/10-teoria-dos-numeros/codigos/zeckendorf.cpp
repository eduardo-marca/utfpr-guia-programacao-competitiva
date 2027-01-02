// Representação de Zeckendorf: n como soma de números de Fibonacci
// (1, 2, 3, 5, 8, ...) distintos e sem dois vizinhos, do maior para o
// menor. O(log n). 1 <= n <= 1e18.
vll zeckendorf(ll n) {
    vll f = {1, 2}, termos;
    while (f.back() + f[sz(f) - 2] <= n) f.push_back(f.back() + f[sz(f) - 2]);
    for (int i = sz(f) - 1; i >= 0; i--)
        if (f[i] <= n) termos.push_back(f[i]), n -= f[i];
    return termos;
}
