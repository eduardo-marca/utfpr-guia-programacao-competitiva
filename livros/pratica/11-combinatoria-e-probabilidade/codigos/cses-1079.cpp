// CSES 1079 (Binomial Coefficients): C(a, b) mod 1e9+7 para até 1e5
// consultas com a <= 1e6. Fatoriais e inversos pré-calculados: O(1)
// por consulta.
// Cole aqui os binomiais da apostila (binomial.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/binomial.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Comb c(1000000);
    int n;
    cin >> n;
    while (n--) {
        int a, b;
        cin >> a >> b;
        cout << c.C(a, b) << '\n';
    }
}
