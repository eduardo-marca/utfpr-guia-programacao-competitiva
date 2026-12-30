// Final 2024 D (Diverse T-Shirts): cada cor de texto ou de fundo é uma
// clique. Reconstrói as cliques, e cada modelo vira uma aresta entre as
// suas duas: a resposta é um emparelhamento máximo. O(N^2 + E sqrt V).
// Cole aqui o Hopcroft-Karp do capítulo de fluxo
#include "capitulos/09-fluxo-e-emparelhamento/codigos/hopcroft-karp.cpp"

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
