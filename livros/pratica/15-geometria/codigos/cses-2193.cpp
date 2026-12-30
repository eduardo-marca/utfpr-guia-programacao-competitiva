// CSES 2193 (Polygon Lattice Points): pontos inteiros no interior e na
// borda de um polígono de vértices inteiros. Borda: soma dos mdc das
// arestas; interior: teorema de Pick. O(n log C).
// Cole aqui o ponto e os polígonos da apostila (ponto.cpp, poligono.cpp):
#include "capitulos/15-geometria/codigos/poligono.cpp"

int main() {
    int n;
    cin >> n;
    vector<Pt<ll>> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    cout << pontos_interiores(p) << ' ' << pontos_borda(p) << '\n';
}
