// Freivalds (Monte Carlo): verifica se A * B == C (matrizes n x n, mod
// p) em O(k n^2) em vez de O(n^3). Sorteia um vetor x e compara
// A(Bx) com Cx. Se A * B != C, cada rodada detecta a diferença com
// probabilidade >= 1/2: erra com probabilidade <= 2^-k.
// Requer aleatorio.cpp (rand_int).
#include "aleatorio.cpp"

bool freivalds(const vector<vll>& A, const vector<vll>& B,
               const vector<vll>& C, ll p, int k = 20) {
    int n = sz(A);
    auto mult = [&](const vector<vll>& M, const vll& x) {
        vll y(n, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) y[i] = (y[i] + M[i][j] * x[j]) % p;
        return y;
    };
    while (k--) {
        vll x(n);
        for (ll& v : x) v = rand_int(0, 1);
        if (mult(A, mult(B, x)) != mult(C, x)) return false;
    }
    return true;
}
