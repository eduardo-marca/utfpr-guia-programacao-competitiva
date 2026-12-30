// Aplicações de corte mínimo. Requer o Dinic (dinic.cpp).
#include "dinic.cpp"

// (1) Caminhos disjuntos em arestas de s a t num grafo dirigido
//     (CSES Distinct Routes): o máximo é o fluxo com capacidades 1;
//     os caminhos saem seguindo arestas com fluxo. O(E sqrt E) aprox.
vector<vi> caminhos_disjuntos(int n, const vector<pii>& arestas,
                              int s, int t) {
    Dinic d(n);
    vi ids;
    for (auto [u, v] : arestas) ids.push_back(d.add(u, v, 1));
    int k = d.maxflow(s, t);
    vector<vi> saida(n);                        // arestas com fluxo, por origem
    for (int i = 0; i < sz(arestas); i++)
        if (d.fluxo_em(ids[i]) > 0)
            saida[arestas[i].first].push_back(arestas[i].second);
    vector<vi> caminhos(k);
    for (auto& c : caminhos) {
        c = {s};
        while (c.back() != t) {                 // cada aresta usada uma vez
            int u = c.back(), v = saida[u].back();
            saida[u].pop_back(), c.push_back(v);
        }
    }
    return caminhos;
}

// (2) Seleção de projetos (fechamento de peso máximo): escolher projetos
//     com lucro[i] (pode ser negativo); requisito {a, b} = "escolher a
//     obriga a escolher b". Lucro máximo = soma dos positivos - corte.
//     Devolve {lucro, escolhidos}.
pair<ll, vector<bool>> selecao_projetos(const vll& lucro,
                                        const vector<pii>& req) {
    int n = sz(lucro), s = n, t = n + 1;
    Dinic d(n + 2);
    ll positivos = 0;
    for (int i = 0; i < n; i++) {
        if (lucro[i] > 0) d.add(s, i, lucro[i]), positivos += lucro[i];
        else d.add(i, t, -lucro[i]);
    }
    for (auto [a, b] : req) d.add(a, b, LLONG_MAX / 4);  // nunca é cortada
    ll lucro_max = positivos - d.maxflow(s, t);
    vector<bool> S = d.lado_s(s), esc(n);
    for (int i = 0; i < n; i++) esc[i] = S[i];
    return {lucro_max, esc};
}
