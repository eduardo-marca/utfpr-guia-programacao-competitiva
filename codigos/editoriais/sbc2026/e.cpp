#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2026 E (Edição de Rede): cada enlace que muda custa 1 se o antigo e o
// novo têm uma ponta em comum, e 2 se não têm. Emparelhamento máximo.

// Emparelhamento bipartido máximo (Hopcroft-Karp): em cada fase, BFS a
// partir dos livres da esquerda calcula camadas e DFS aumenta por um
// conjunto maximal de caminhos mínimos disjuntos. O(E sqrt V).
// Esquerda 0..nl-1, direita 0..nr-1; adj[u] = vizinhos na direita.
struct HopcroftKarp {
    int nl, nr;
    const vector<vi>& adj;
    vi par_esq, par_dir, dist;
    HopcroftKarp(int nl, int nr, const vector<vi>& adj)
        : nl(nl), nr(nr), adj(adj), par_esq(nl, -1), par_dir(nr, -1), dist(nl) {}
    bool bfs() {
        vi fila;
        for (int u = 0; u < nl; u++)
            if (par_esq[u] == -1) dist[u] = 0, fila.push_back(u);
            else dist[u] = -1;
        bool achou = false;
        for (int i = 0; i < sz(fila); i++) {
            int u = fila[i];
            for (int v : adj[u]) {
                int w = par_dir[v];
                if (w == -1) achou = true;      // caminho até um livre
                else if (dist[w] == -1) dist[w] = dist[u] + 1, fila.push_back(w);
            }
        }
        return achou;
    }
    bool dfs(int u) {
        for (int v : adj[u]) {
            int w = par_dir[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                par_esq[u] = v, par_dir[v] = u;
                return true;
            }
        }
        dist[u] = -1;                           // beco sem saída nesta fase
        return false;
    }
    int resolve() {
        int r = 0;
        while (bfs())
            for (int u = 0; u < nl; u++)
                if (par_esq[u] == -1 && dfs(u)) r++;
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m1, m2;
    cin >> n >> m1 >> m2;
    set<pii> a, b;
    for (int i = 0; i < m1 + m2; i++) {
        int u, v;
        cin >> u >> v;
        (i < m1 ? a : b).insert(minmax(u, v));
    }
    vector<pii> sai, entra;
    set_difference(all(a), all(b), back_inserter(sai));
    set_difference(all(b), all(a), back_inserter(entra));
    int d = m1 == m2 ? sz(sai) : 0;
    vector<vi> adj(d);
    for (int i = 0; i < d; i++)
        for (int j = 0; j < d; j++) {
            auto [u, v] = sai[i];
            auto [x, y] = entra[j];
            if (u == x || u == y || v == x || v == y) adj[i].push_back(j);
        }
    int par = HopcroftKarp(d, d, adj).resolve();
    cout << (m1 != m2 ? -1 : 2 * d - par) << '\n';
}
