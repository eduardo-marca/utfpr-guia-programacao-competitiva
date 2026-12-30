// CSES 2417 (Counting Coprime Pairs): pares com mdc 1. Inclusão-exclusão
// pelos divisores comuns, com a função de Möbius: a resposta é a soma
// de mu(d) * C(c_d, 2), em que c_d é quantos números são múltiplos de d.
// O(M log M), M = 1e6.
// Cole aqui a função de Möbius da apostila (mobius.cpp):
#include "capitulos/10-teoria-dos-numeros/codigos/mobius.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int M = 1000000;
    int n;
    cin >> n;
    vi freq(M + 1, 0);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        freq[x]++;
    }
    vi mu = crivo_mu(M);
    ll pares = 0;
    for (int d = 1; d <= M; d++) {
        if (mu[d] == 0) continue;
        ll c = 0;                           // múltiplos de d na lista
        for (int k = d; k <= M; k += d) c += freq[k];
        pares += mu[d] * (c * (c - 1) / 2);
    }
    cout << pares << '\n';
}
