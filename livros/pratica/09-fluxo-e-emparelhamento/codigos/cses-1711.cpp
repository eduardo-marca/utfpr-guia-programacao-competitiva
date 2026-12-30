// CSES 1711 (Distinct Routes): o maior número de caminhos de 1 a n num
// grafo dirigido sem repetir arestas (entre todos os caminhos), e os
// caminhos. Fluxo com capacidades 1 e decomposição. O(m sqrt m) aprox.
// Cole aqui as aplicações de fluxo da apostila (dinic.cpp,
// fluxo-aplicacoes.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/fluxo-aplicacoes.cpp"

int main() {
    int n, m;
    cin >> n >> m;
    vector<pii> arestas(m);
    for (auto& [a, b] : arestas) cin >> a >> b, a--, b--;
    vector<vi> cam = caminhos_disjuntos(n, arestas, 0, n - 1);
    cout << sz(cam) << '\n';
    for (auto& c : cam) {
        cout << sz(c) << '\n';
        for (int i = 0; i < sz(c); i++) cout << c[i] + 1 << " \n"[i == sz(c) - 1];
    }
}
