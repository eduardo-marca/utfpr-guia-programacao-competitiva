// CSES 2192 (Point in Polygon): para cada ponto, dentro, fora ou na
// borda de um polígono simples. Teste do raio (paridade de cruzamentos),
// tudo com inteiros. O(nm).
// Cole aqui o ponto e os polígonos da apostila (ponto.cpp, poligono.cpp):
#include "capitulos/15-geometria/codigos/poligono.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<Pt<ll>> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    while (m--) {
        Pt<ll> q;
        cin >> q.x >> q.y;
        int r = em_poligono(p, q);
        cout << (r == 1 ? "INSIDE" : r == 0 ? "BOUNDARY" : "OUTSIDE") << '\n';
    }
}
