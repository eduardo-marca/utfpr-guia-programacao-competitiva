// Green Hackenbush: grafo não dirigido em que o vértice 0 é o chão (ligue
// a ele tudo o que toca o chão). Uma jogada apaga uma aresta, e some o que
// ficar desconectado do chão. Devolve o Grundy. Princípio da fusão: cada
// componente 2-aresta-conexa vira um vértice com um laço por aresta (e um
// laço vale 1); princípio dos dois-pontos na árvore de pontes que sobra:
// g(v) = XOR dos (g(filho) + 1), XOR 1 se v tem um número ímpar de laços.
// O(n + m). Usa Pontes (Cap. 7).
#include "../../07-grafos/codigos/pontes.cpp"
int hackenbush(int n, const vector<pii>& arestas) {
    Pontes P(n);
    for (auto [u, v] : arestas) P.add(u, v);
    P.resolve();
    vi comp(n, -1), lacos;
    vector<vector<pii>> arv;                  // árvore das componentes
    for (int s = 0; s < n; s++) {
        if (comp[s] != -1) continue;
        int c = sz(lacos);
        lacos.push_back(0), arv.push_back({});
        vi fila = {s};
        comp[s] = c;
        for (int k = 0; k < sz(fila); k++)
            for (auto [v, id] : P.adj[fila[k]])
                if (!P.ponte[id] && comp[v] == -1)
                    comp[v] = c, fila.push_back(v);
    }
    for (int id = 0; id < sz(arestas); id++) {
        int a = comp[arestas[id].first], b = comp[arestas[id].second];
        if (P.ponte[id]) arv[a].push_back({b, id}), arv[b].push_back({a, id});
        else lacos[a]++;
    }
    auto g = [&](auto& self, int c, int pai) -> int {
        int r = lacos[c] & 1;
        for (auto [d, id] : arv[c])
            if (id != pai) r ^= self(self, d, id) + 1;
        return r;
    };
    return g(g, comp[0], -1);
}
