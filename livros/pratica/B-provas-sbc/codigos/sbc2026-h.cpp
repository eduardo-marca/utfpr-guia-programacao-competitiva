// SBC 2026 H (Semáforos): no vetor de diferenças, cada dispositivo troca
// os pontos L e R+1. Dá para zerar se cada componente tem um número par
// de pontos em 1. O((N + M) alfa(N)).
// Cole aqui a DSU do capítulo de estruturas de dados
#include "capitulos/05-estruturas-de-dados/codigos/dsu.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vi v(n + 2, 0), par(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> v[i];
    DSU d(n + 2);
    while (m--) {
        int l, r;
        cin >> l >> r;
        d.unir(l, r + 1);
    }
    for (int i = 1; i <= n + 1; i++) par[d.find(i)] ^= v[i] ^ v[i - 1];
    cout << (count(all(par), 1) ? "NO" : "YES") << '\n';
}
