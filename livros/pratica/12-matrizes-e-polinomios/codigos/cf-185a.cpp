// Codeforces 185A (Plant): um triângulo "para cima" vira, a cada ano,
// 3 para cima e 1 para baixo; um para baixo vira 3 para baixo e 1 para
// cima. Quantos para cima depois de n anos, mod 1e9+7?
// (cima, baixo) evolui pela matriz [[3, 1], [1, 3]]. O(log n).
// Cole aqui as matrizes da apostila (matriz.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/matriz.cpp"

int main() {
    ll n;
    cin >> n;
    Mat M = {{3, 1}, {1, 3}};
    cout << pot(M, n)[0][0] << '\n';    // começa com (1, 0)
}
