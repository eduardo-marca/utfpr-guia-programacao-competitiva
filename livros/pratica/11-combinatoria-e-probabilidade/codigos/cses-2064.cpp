// CSES 2064 (Bracket Sequences I): sequências válidas de parênteses de
// tamanho n: 0 se n é ímpar, senão o número de Catalan C_{n/2} =
// C(n, n/2) / (n/2 + 1). O(n).
// Cole aqui os binomiais da apostila (binomial.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/binomial.cpp"

int main() {
    int n;
    cin >> n;
    if (n % 2) {
        cout << 0 << '\n';
    } else {
        Comb c(n);
        int k = n / 2;
        cout << c.C(n, k) * Comb::pot(k + 1, P - 2) % P << '\n';
    }
}
