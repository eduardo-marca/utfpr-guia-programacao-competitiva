#include <bits/stdc++.h>
using namespace std;

// Fluxo máximo por caminhos aumentantes (Ford-Fulkerson).
struct Fluxo {
    struct Aresta {
        int para, cap;
    };
    vector<Aresta> ar;        // a aresta e^1 é a reversa de e
    vector<vector<int>> adj;  // índices das arestas que saem do vértice
    vector<bool> visto;

    Fluxo(int n) : adj(n) {}

    void liga(int a, int b, int cap) {
        adj[a].push_back(ar.size());
        ar.push_back({b, cap});
        adj[b].push_back(ar.size());
        ar.push_back({a, 0});
    }
    // Procura um caminho de v até t e passa 1 unidade por ele.
    bool aumenta(int v, int t) {
        if (v == t) return true;
        visto[v] = true;
        for (int e : adj[v])
            if (ar[e].cap > 0 && !visto[ar[e].para] && aumenta(ar[e].para, t)) {
                ar[e].cap--;
                ar[e ^ 1].cap++;
                return true;
            }
        return false;
    }
    int maximo(int s, int t) {
        int total = 0;
        while (visto.assign(adj.size(), false), aumenta(s, t)) total++;
        return total;
    }
};

int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& linha : g) cin >> linha;

    const int INF = 1e9;  // aresta que nunca pode ser cortada
    int s = h * w, t = s + 1, mais = 0;
    Fluxo f(h * w + 2);
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) {
            if (g[i][j] == '#') continue;
            int v = i * w + j;
            if (g[i][j] == '+') {
                f.liga(s, v, 1);  // cortar: abrir mão deste '+'
                mais++;
            } else {
                f.liga(v, t, 1);  // cortar: aceitar este '-'
            }
            // Manter v obriga a manter quem alcança v em um passo.
            if (j > 0 && g[i][j - 1] != '#') f.liga(v, v - 1, INF);
            if (j + 1 < w && g[i][j + 1] != '#') f.liga(v, v + 1, INF);
            if (i > 0 && g[i - 1][j] != '#') f.liga(v, v - w, INF);
        }
    cout << mais - f.maximo(s, t) << '\n';
}
