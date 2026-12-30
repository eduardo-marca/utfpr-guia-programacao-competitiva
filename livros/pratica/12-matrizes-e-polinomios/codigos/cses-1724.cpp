// CSES 1724 (Graph Paths II): menor peso de um passeio de 1 a n com
// exatamente k arestas, ou -1. Potência k no produto (min, +).
// O(n^3 log k).
// Cole aqui as matrizes da apostila (matriz.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/matriz.cpp"

int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    Mat A(n, vll(n, INFM));
    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        A[a - 1][b - 1] = min(A[a - 1][b - 1], c);
    }
    Mat R(n, vll(n, INFM));             // identidade do (min, +)
    for (int i = 0; i < n; i++) R[i][i] = 0;
    for (; k > 0; k >>= 1, A = mult_minplus(A, A))
        if (k & 1) R = mult_minplus(R, A);
    ll r = R[0][n - 1];
    cout << (r >= INFM ? -1 : r) << '\n';
}
