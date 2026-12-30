// CSES 2191 (Polygon Area): o DOBRO da área de um polígono simples de
// vértices inteiros (sempre inteiro). Fórmula do laço. O(n).
// Cole aqui o ponto e os polígonos da apostila (ponto.cpp, poligono.cpp):
#include "capitulos/15-geometria/codigos/poligono.cpp"

int main() {
    int n;
    cin >> n;
    vector<Pt<ll>> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    cout << llabs(area2(p)) << '\n';
}
