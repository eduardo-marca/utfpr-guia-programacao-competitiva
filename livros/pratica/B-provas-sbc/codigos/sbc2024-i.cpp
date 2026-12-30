// SBC 2024 I (Ingredientes Alergênicos): 2^(comidas coprimas com x).
// Conta as comidas com um crivo de múltiplos e a função de Möbius.
// O(V log V), com V = 10^6.
// Cole aqui o crivo de Möbius da apostila (mobius.cpp, parte 1):
#include "capitulos/10-teoria-dos-numeros/codigos/mobius.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int V = 1000000, MOD = 1000000007;
    int n, q;
    cin >> n;
    vi qtd(V + 1, 0), coprimas(V + 1, 0), pot(n + 1, 1), mu = crivo_mu(V);
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        qtd[v]++;
        pot[i + 1] = 2 * pot[i] % MOD;
    }
    for (int d = 1; d <= V; d++) {
        if (mu[d] == 0) continue;
        int multiplos = 0;             // comidas divisíveis por d
        for (int k = d; k <= V; k += d) multiplos += qtd[k];
        if (multiplos == 0) continue;
        for (int k = d; k <= V; k += d) coprimas[k] += mu[d] * multiplos;
    }
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        cout << pot[coprimas[x]] << '\n';
    }
}
