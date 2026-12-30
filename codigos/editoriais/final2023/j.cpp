#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2023 J (Journey of the Robber): das cidades mais ricas para as mais
// pobres, a árvore de centroides guarda a mais próxima já inserida, com
// empate pelo menor número. O(N log N).

// Decomposição em centroides. Árvore 0..n-1. O centroide de uma árvore
// é um vértice cuja remoção deixa componentes com <= metade dos vértices.
// Constrói a árvore de centroides: pc[v] = pai de v nela (-1 na raiz),
// nivel[v] = profundidade nela (<= log2 n) e dist[v][i] = distância,
// na árvore original, de v ao seu ancestral de nível i. O(n log n).
// Exemplo (Xenia and Tree): marca(v) e mais_proximo(v) = distância de
// v ao vértice marcado mais próximo, em O(log n) cada.
struct Centroide {
    vector<vi> adj, dist;
    vi pc, nivel, tam, pa;
    vector<bool> rem;                       // já virou centroide
    vll melhor;                             // para o exemplo
    Centroide(const vector<vi>& g)
        : adj(g), dist(sz(g)), pc(sz(g), -1), nivel(sz(g)), tam(sz(g)),
          pa(sz(g)), rem(sz(g), false), melhor(sz(g), LLONG_MAX / 2) {
        if (sz(g)) constroi(0, -1, 0);
    }
    vi bfs(int r) {          // componente de r (sem removidos), com pais
        vi ord = {r};
        pa[r] = -1;
        for (int i = 0; i < sz(ord); i++)
            for (int w : adj[ord[i]])
                if (!rem[w] && w != pa[ord[i]])
                    pa[w] = ord[i], ord.push_back(w);
        return ord;
    }
    void constroi(int r, int p, int nv) {
        vi ord = bfs(r);
        for (int v : ord) tam[v] = 1;
        for (int i = sz(ord) - 1; i > 0; i--) tam[pa[ord[i]]] += tam[ord[i]];
        int c = r, tot = sz(ord);
        for (bool mudou = true; mudou;) {   // desce rumo à metade pesada
            mudou = false;
            for (int w : adj[c])
                if (!rem[w] && w != pa[c] && 2 * tam[w] > tot) {
                    c = w, mudou = true;
                    break;
                }
        }
        pc[c] = p, nivel[c] = nv, rem[c] = true;
        dist[c].push_back(0);               // distâncias a partir de c
        vi fila = {c};
        pa[c] = -1;
        for (int i = 0; i < sz(fila); i++)
            for (int w : adj[fila[i]])
                if (!rem[w] && w != pa[fila[i]]) {
                    pa[w] = fila[i], fila.push_back(w);
                    dist[w].push_back(dist[fila[i]].back() + 1);
                }
        for (int w : adj[c])
            if (!rem[w]) constroi(w, c, nv + 1);
    }
    void marca(int v) {                     // sobe pelos ancestrais
        for (int a = v; a != -1; a = pc[a])
            melhor[a] = min(melhor[a], (ll)dist[v][nivel[a]]);
    }
    ll mais_proximo(int v) {                // LLONG_MAX / 2: nenhum
        ll r = LLONG_MAX / 2;
        for (int a = v; a != -1; a = pc[a])
            r = min(r, melhor[a] + dist[v][nivel[a]]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vi> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    Centroide c(adj);
    const int INF = 1e9;
    // perto[a]: (distância até o centroide a, cidade).
    vector<pii> perto(n, {INF, -1});
    vi resp(n);
    for (int v = n - 1; v >= 0; v--) {
        pii melhor = {INF, v};            // a mais rica fica onde está
        for (int a = v; a != -1; a = c.pc[a]) {
            auto [d, w] = perto[a];
            if (w != -1) melhor = min(melhor, {d + c.dist[v][c.nivel[a]], w});
        }
        resp[v] = melhor.second;
        for (int a = v; a != -1; a = c.pc[a])
            perto[a] = min(perto[a], {c.dist[v][c.nivel[a]], v});
    }
    for (int v = 0; v < n; v++) cout << resp[v] + 1 << " \n"[v == n - 1];
}
