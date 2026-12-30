// CSES 2194 (Minimum Euclidean Distance): menor distância ao quadrado
// entre dois dos n pontos. Varredura em x com um set ordenado por y.
// O(n log n).
// Cole aqui o par mais próximo da apostila (ponto.cpp, par-proximo.cpp):
#include "capitulos/15-geometria/codigos/par-proximo.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Pt<ll>> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    cout << get<0>(par_proximo(p)) << '\n';
}
