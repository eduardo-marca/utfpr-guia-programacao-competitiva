#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// Final 2024 D (Diverse T-Shirts): cada cor de texto ou de fundo é uma
// clique. Reconstrói as cliques, e cada modelo vira uma aresta entre as
// suas duas: a resposta é um emparelhamento máximo. O(N^2 + E sqrt V).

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
    int n;
    cin >> n;
    vector<string> a(n);
    for (auto& s : a) cin >> s;
    vector<vi> cl(n), membros;                     // cliques de cada modelo
    auto nova = [&](const vi& v) {
        for (int x : v) cl[x].push_back(sz(membros));
        membros.push_back(v);
    };
    for (int v = 0; v < n; v++) {
        vector<bool> visto(n, false);              // vizinhos já explicados
        for (int c : cl[v])
            for (int x : membros[c]) visto[x] = true;
        for (int u = 0; u < n; u++) {
            if (a[v][u] == '0' || visto[u]) continue;
            vi q = {v, u};
            for (int w = 0; w < n; w++)
                if (a[v][w] == '1' && a[u][w] == '1') q.push_back(w);
            for (int x : q) visto[x] = true;
            nova(q);
        }
        while (sz(cl[v]) < 2) nova({v});           // cor só deste modelo
    }
    // cada modelo liga uma clique de texto a uma de fundo: bipartição
    int k = sz(membros);
    vi lado(k, -1);
    for (int s = 0; s < k; s++) {
        if (lado[s] != -1) continue;
        vi fila = {s};
        lado[s] = 0;
        for (int i = 0; i < sz(fila); i++)
            for (int x : membros[fila[i]])
                for (int c : cl[x])
                    if (lado[c] == -1)
                        lado[c] = !lado[fila[i]], fila.push_back(c);
    }
    vector<vi> adj(k);
    for (int v = 0; v < n; v++) {
        int x = cl[v][0], y = cl[v][1];
        if (lado[x]) swap(x, y);
        adj[x].push_back(y);
    }
    cout << HopcroftKarp(k, k, adj).resolve() << '\n';
}
