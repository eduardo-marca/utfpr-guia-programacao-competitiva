// Teorema de König: em grafo bipartido, cobertura mínima por vértices
// = emparelhamento máximo. A partir dos livres da esquerda, marque os
// vértices alcançáveis por caminhos alternantes (aresta livre para a
// direita, aresta do emparelhamento de volta). Cobertura: esquerda NÃO
// marcada + direita marcada. Conjunto independente máximo: o complemento.
// Requer o Hopcroft-Karp. O(E sqrt V).
#include "hopcroft-karp.cpp"

// devolve {cobertura da esquerda, cobertura da direita}
pair<vector<bool>, vector<bool>> cobertura_minima(int nl, int nr,
                                                  const vector<vi>& adj) {
    HopcroftKarp hk(nl, nr, adj);
    hk.resolve();
    vector<bool> me(nl, false), md(nr, false);     // marcados
    vi fila;
    for (int u = 0; u < nl; u++)
        if (hk.par_esq[u] == -1) me[u] = true, fila.push_back(u);
    for (int i = 0; i < sz(fila); i++)
        for (int v : adj[fila[i]])
            if (!md[v]) {
                md[v] = true;
                // v está emparelhado (senão haveria caminho aumentante)
                int w = hk.par_dir[v];
                if (w != -1 && !me[w]) me[w] = true, fila.push_back(w);
            }
    vector<bool> ce(nl), cd(nr);
    for (int u = 0; u < nl; u++) ce[u] = !me[u];
    for (int v = 0; v < nr; v++) cd[v] = md[v];
    return {ce, cd};
}

// Cobertura mínima de um DAG por caminhos disjuntos em vértices:
// n - emparelhamento máximo no bipartido (saída u) -> (entrada v).
// Devolve os caminhos.
vector<vi> cobertura_caminhos(int n, const vector<pii>& arestas) {
    vector<vi> adj(n);
    for (auto [u, v] : arestas) adj[u].push_back(v);
    HopcroftKarp hk(n, n, adj);
    hk.resolve();
    vector<vi> caminhos;
    for (int v = 0; v < n; v++) {
        if (hk.par_dir[v] != -1) continue;      // v tem antecessor: não começa
        caminhos.push_back({v});
        while (hk.par_esq[caminhos.back().back()] != -1)
            caminhos.back().push_back(hk.par_esq[caminhos.back().back()]);
    }
    return caminhos;
}
