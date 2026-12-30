// CSES 1723 (Graph Paths I): número de passeios de 1 a n com exatamente
// k arestas num grafo dirigido (aceita arestas repetidas), mod 1e9+7.
// A potência k da matriz de adjacência conta os passeios. O(n^3 log k).
// Cole aqui as matrizes da apostila (matriz.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/matriz.cpp"

int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    Mat A(n, vll(n, 0));
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        A[a - 1][b - 1]++;              // arestas paralelas contam a mais
    }
    cout << pot(A, k)[0][n - 1] << '\n';
}
