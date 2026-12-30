// CSES 2195 (Convex Hull): o fecho convexo, INCLUINDO os pontos que
// ficam sobre as arestas. Andrew com a condição de descarte trocada:
// só descarta quando a curva é para a direita (ccw < 0). O(n log n).
// Cole aqui o ponto da apostila (ponto.cpp):
#include "capitulos/15-geometria/codigos/ponto.cpp"

vector<Pt<ll>> fecho_com_colineares(vector<Pt<ll>> p) {
    sort(all(p));
    p.erase(unique(all(p)), p.end());
    int n = sz(p);
    if (n <= 2) return p;
    vector<Pt<ll>> h;
    for (int i = 0; i < n; i++) {                   // parte de baixo
        while (sz(h) >= 2 && ccw(h[sz(h) - 2], h.back(), p[i]) < 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    if (sz(h) == n) return h;     // todos colineares: já estão todos aqui
    for (int i = n - 2, t = sz(h) + 1; i >= 0; i--) {   // parte de cima
        while (sz(h) >= t && ccw(h[sz(h) - 2], h.back(), p[i]) < 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();                                   // o 1º ponto se repete
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Pt<ll>> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    vector<Pt<ll>> h = fecho_com_colineares(p);
    cout << sz(h) << '\n';
    for (auto v : h) cout << v.x << ' ' << v.y << '\n';
}
