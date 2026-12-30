// CSES 1673 (High Score): maior pontuação de 1 a n, podendo repetir
// túneis; -1 se é ilimitada. Com os pesos trocados de sinal, é o menor
// caminho; ilimitado = ciclo negativo num caminho de 1 a n, o que o
// Bellman-Ford da apostila marca com -INF. O(n m).
// Cole aqui o Bellman-Ford da apostila (bellman-ford.cpp):
#include "capitulos/07-grafos/codigos/bellman-ford.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, ll>> arestas(m);
    for (auto& [a, b, x] : arestas) {
        cin >> a >> b >> x;
        a--, b--, x = -x;                    // maximizar x = minimizar -x
    }
    vll dist = bellman_ford(n, arestas, 0);
    if (dist[n - 1] == -INF) cout << -1 << '\n';
    else cout << -dist[n - 1] << '\n';
}
