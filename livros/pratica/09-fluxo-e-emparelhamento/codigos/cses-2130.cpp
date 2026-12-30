// CSES 2130 (Distinct Routes II): k caminhos de 1 a n num grafo
// dirigido, sem repetir arestas, usando o menor total de arestas; -1 se
// não há k caminhos. Fluxo de custo mínimo (capacidade 1, custo 1).
// Cole aqui o fluxo de custo mínimo da apostila (mcmf.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/mcmf.cpp"

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    MCMF f(n);
    vector<pii> arestas(m);
    vi ids(m);
    for (int i = 0; i < m; i++) {
        auto& [a, b] = arestas[i];
        cin >> a >> b, a--, b--;
        ids[i] = f.add(a, b, 1, 1);
    }
    auto [fl, custo] = f.fluxo(0, n - 1, k);
    if (fl < k) {
        cout << -1 << '\n';
        k = 0;                          // nenhum caminho a imprimir
    } else {
        cout << custo << '\n';
    }
    vector<vi> saida(n);                // arestas com fluxo, por origem
    for (int i = 0; i < m; i++)
        if (f.e[ids[i] ^ 1].cap > 0) saida[arestas[i].first].push_back(arestas[i].second);
    for (int j = 0; j < k; j++) {
        vi c = {0};
        while (c.back() != n - 1) {
            int u = c.back(), v = saida[u].back();
            saida[u].pop_back(), c.push_back(v);
        }
        cout << sz(c) << '\n';
        for (int i = 0; i < sz(c); i++) cout << c[i] + 1 << " \n"[i == sz(c) - 1];
    }
}
