// CSES 1696 (School Dance): n meninos, m meninas e k pares possíveis;
// o maior número de pares que dançam ao mesmo tempo, e quais.
// Emparelhamento bipartido máximo com Hopcroft-Karp. O(k sqrt(n + m)).
// Cole aqui o Hopcroft-Karp da apostila (hopcroft-karp.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/hopcroft-karp.cpp"

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vi> adj(n);
    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    HopcroftKarp hk(n, m, adj);
    cout << hk.resolve() << '\n';
    for (int u = 0; u < n; u++)
        if (hk.par_esq[u] != -1) cout << u + 1 << ' ' << hk.par_esq[u] + 1 << '\n';
}
