#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2025 E (Expansão rodoviária): dado o quadrado de uma árvore, achar a
// árvore. Dois vértices com exatamente dois vizinhos em comum entregam uma
// aresta; dela, o resto sai por interseções de vizinhanças. O(N + M).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        g[a].push_back(b), g[b].push_back(a);
    }
    vector<vi> arv(n);
    // Monta em arv a árvore com raiz v, dados todos os vizinhos de v nela,
    // e diz se o quadrado dela é o mapa.
    auto tenta = [&](int v, const vi& viz) {
        for (vi& a : arv) a.clear();
        vi pai(n, -1), fila = {v}, marca(n, -1);
        pai[v] = v;
        auto liga = [&](int a, int filho) {
            pai[filho] = a;
            arv[a].push_back(filho), arv[filho].push_back(a);
            fila.push_back(filho);
        };
        for (int u : viz) liga(v, u);
        for (int i = 0; i < sz(fila); i++) {
            int x = fila[i];
            for (int y : g[x]) marca[y] = x;
            // netos de x: vizinhos de um filho e de x ainda sem pai
            vi filhos;
            for (int u : arv[x]) if (u != pai[x]) filhos.push_back(u);
            for (int u : filhos)
                for (int y : g[u])
                    if (marca[y] == x && pai[y] < 0) liga(u, y);
        }
        if (sz(fila) < n) return false;
        ll total = n - 1;               // arestas do quadrado
        for (vi& a : arv) total += (ll)sz(a) * (sz(a) - 1) / 2;
        if (total != m) return false;
        fill(all(marca), -1);
        for (int x = 0; x < n; x++) {   // o quadrado está contido no mapa?
            for (int y : g[x]) marca[y] = x;
            marca[x] = x;
            for (int u : arv[x]) {
                if (marca[u] != x) return false;
                for (int y : arv[u]) if (marca[y] != x) return false;
            }
        }
        return true;
    };
    int x = 0;
    while (x < n && sz(g[x]) == n - 1) x++;
    bool ok = false;
    if (x == n) {                       // mapa completo: uma estrela serve
        ok = tenta(0, g[0]);
    } else {
        // vizinhos em comum de x com cada y: só importa se são dois
        vi qtd(n, 0), viz_x(n, 0);
        for (int a : g[x]) viz_x[a] = 1;
        viz_x[x] = 1;
        for (int a : g[x]) for (int y : g[a]) qtd[y]++;
        int y = 0;
        while (y < n && (viz_x[y] || qtd[y] != 2)) y++;
        if (y < n) {
            vi par;                     // a aresta da árvore
            for (int a : g[y]) if (viz_x[a]) par.push_back(a);
            vi do_par(n, 0), lado = {x};
            for (int a : g[par[0]]) do_par[a]++;
            for (int a : g[par[1]]) do_par[a]++;
            for (int a : g[x]) if (do_par[a] == 2) lado.push_back(a);
            for (int v = 0; v < 2 && !ok; v++) {
                vi viz = lado;          // x e seu grupo penduram em par[v]
                viz.push_back(par[1 - v]);
                ok = tenta(par[v], viz);
            }
        }
    }
    if (!ok) {
        cout << "*\n";
    } else {
        for (int a = 0; a < n; a++)
            for (int b : arv[a])
                if (a < b) cout << a + 1 << ' ' << b + 1 << '\n';
    }
}
