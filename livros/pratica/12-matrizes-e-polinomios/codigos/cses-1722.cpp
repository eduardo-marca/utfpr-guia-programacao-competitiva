// CSES 1722 (Fibonacci Numbers): F(n) mod 1e9+7, com n até 1e18.
// (F(n+1), F(n)) = M^n (F(1), F(0)), M = [[1, 1], [1, 0]]. O(log n).
// Cole aqui as matrizes da apostila (matriz.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/matriz.cpp"

int main() {
    ll n;
    cin >> n;
    Mat M = {{1, 1}, {1, 0}};
    cout << pot(M, n)[1][0] << '\n';   // M^n = [[F(n+1), F(n)], [F(n), F(n-1)]]
}
