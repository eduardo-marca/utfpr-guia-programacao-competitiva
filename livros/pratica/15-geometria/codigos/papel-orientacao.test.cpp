// Confere o exercício de papel "papel-orientacao".
// Cole aqui o ponto e os segmentos da apostila (segmentos.cpp):
#include "capitulos/15-geometria/codigos/segmentos.cpp"

int main() {
    Pt<ll> a(1, 1), b(5, 3), c(2, 4), d(4, 0);
    // (a) cross(b - a, c - a) = 4*3 - 2*1 = 10 > 0: c à esquerda
    assert(cross(b - a, c - a) == 10 && ccw(a, b, c) == 1);
    // (b) d: 4*(-1) - 2*3 = -10 < 0: à direita
    assert(cross(b - a, d - a) == -10 && ccw(a, b, d) == -1);
    // (c) os segmentos ab e cd se cruzam: c e d em lados opostos de ab,
    //     a e b em lados opostos de cd
    assert(cross(d - c, a - c) == -10 && cross(d - c, b - c) == 10);
    assert(intersectam(a, b, c, d));
    // (d) área do triângulo abc = 10 / 2 = 5
    assert(cross(b - a, c - a) / 2 == 5);
}
