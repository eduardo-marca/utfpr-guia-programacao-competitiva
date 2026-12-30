// A árvore P (padrão, m vértices) aparece dentro da árvore G (n)? Isto é,
// há um pedaço CONEXO de G isomorfo a P? DP em (vértice de G, de onde
// vim; vértice de P), com um emparelhamento de filhos por estado: O(n m)
// estados e, no total, no máximo O(n^2 m^2), bem menos na prática.
// Requer kuhn.cpp.
#include "../../09-fluxo-e-emparelhamento/codigos/kuhn.cpp"

struct SubarvoreIsomorfa {
    const vector<vi>&g, &p;
    vector<vi> filhos;                    // P com raiz em 0
    vector<vector<vector<signed char>>> memo;     // [u][índice do pai][v]
    SubarvoreIsomorfa(const vector<vi>& g, const vector<vi>& p)
        : g(g), p(p), filhos(sz(p)), memo(sz(g)) {
        vi pai(sz(p), -1), ordem = {0};
        for (int i = 0; i < sz(ordem); i++) {
            int u = ordem[i];
            for (int v : p[u])
                if (v != pai[u])
                    pai[v] = u, filhos[u].push_back(v), ordem.push_back(v);
        }
        for (int u = 0; u < sz(g); u++)
            memo[u].assign(sz(g[u]) + 1, vector<signed char>(sz(p), -1));
    }
    // a subárvore de v em P cabe em G com v em u, sem usar o vizinho
    // g[u][ip]? (ip = grau de u: todos os vizinhos são livres)
    bool cabe(int u, int ip, int v) {
        int gu = sz(g[u]), k = sz(filhos[v]);
        if (k > gu - (ip < gu)) return false;
        if (memo[u][ip][v] != -1) return memo[u][ip][v];
        vector<vi> adj(k);                // filho de v -> vizinho de u
        for (int j = 0; j < gu; j++) {
            if (j == ip) continue;
            int w = g[u][j];
            int iu = int(find(all(g[w]), u) - g[w].begin());
            for (int i = 0; i < k; i++)
                if (cabe(w, iu, filhos[v][i])) adj[i].push_back(j);
        }
        return memo[u][ip][v] = Kuhn(k, gu, adj).resolve() == k;
    }
    bool existe() {
        for (int u = 0; u < sz(g); u++)
            if (cabe(u, sz(g[u]), 0)) return true;
        return false;
    }
};
