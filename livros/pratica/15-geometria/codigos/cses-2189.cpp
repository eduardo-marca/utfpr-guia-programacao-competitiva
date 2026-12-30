// CSES 2189 (Point Location Test): p3 está à esquerda, à direita ou
// sobre a reta orientada p1 -> p2? Sinal do produto vetorial. O(1).
// Cole aqui o ponto da apostila (ponto.cpp):
#include "capitulos/15-geometria/codigos/ponto.cpp"

int main() {
    int t;
    cin >> t;
    while (t--) {
        Pt<ll> a, b, c;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
        int s = ccw(a, b, c);
        cout << (s > 0 ? "LEFT" : s < 0 ? "RIGHT" : "TOUCH") << '\n';
    }
}
