// Codeforces 227A (Where do I Turn?): o herói anda de A para B e, em B,
// vai para C. Deve virar à esquerda, à direita ou seguir em frente?
// Sinal de cross(B - A, C - B). O(1).
// Cole aqui o ponto da apostila (ponto.cpp):
#include "capitulos/15-geometria/codigos/ponto.cpp"

int main() {
    Pt<ll> a, b, c;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
    int s = ccw(a, b, c);
    cout << (s > 0 ? "LEFT" : s < 0 ? "RIGHT" : "TOWARDS") << '\n';
}
