// CSES 1713 (Counting Divisors): número de divisores de até 1e5 números
// x <= 1e6. Crivo linear uma vez; cada x é fatorado pelo menor fator
// primo em O(log x), e d(x) = prod (e + 1). O(M + n log M).
// Cole aqui o crivo e a fatoração da apostila (crivo.cpp, fatoracao.cpp):
#include "capitulos/10-teoria-dos-numeros/codigos/crivo.cpp"
#include "capitulos/10-teoria-dos-numeros/codigos/fatoracao.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    CrivoLinear cr(1000000);
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        cout << num_divisores(fatora_spf(x, cr.spf)) << '\n';
    }
}
