// CSES 1716 (Distributing Apples): maneiras de dar m maçãs iguais a n
// crianças (cada uma pode ficar sem nenhuma), módulo 1e9+7. Stars and
// bars: C(m + n - 1, n - 1). O(n + m) de pré-cálculo.
// Cole aqui os binomiais da apostila (binomial.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/binomial.cpp"

int main() {
    int n, m;
    cin >> n >> m;
    Comb c(n + m);
    cout << c.estrelas(m, n) << '\n';   // x_1 + ... + x_n = m, x_i >= 0
}
