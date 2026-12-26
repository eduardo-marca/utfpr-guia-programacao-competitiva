// Retas e segmentos. Requer o Código do ponto (ponto.cpp).
#include "ponto.cpp"

// p está no segmento [a, b] (inclusive as pontas)?
template<class T> bool no_segmento(Pt<T> p, Pt<T> a, Pt<T> b) {
    return ccw(a, b, p) == 0 && sgn(dot(a - p, b - p)) <= 0;
}

// Os segmentos [a, b] e [c, d] têm algum ponto em comum? Exato com ll.
template<class T> bool intersectam(Pt<T> a, Pt<T> b, Pt<T> c, Pt<T> d) {
    int d1 = ccw(a, b, c), d2 = ccw(a, b, d);
    int d3 = ccw(c, d, a), d4 = ccw(c, d, b);
    if (d1 * d2 < 0 && d3 * d4 < 0) return true;   // cruzamento próprio
    return no_segmento(c, a, b) || no_segmento(d, a, b) ||
           no_segmento(a, c, d) || no_segmento(b, c, d);
}

// Interseção das RETAS ab e cd, que não podem ser paralelas
// (cross(b - a, d - c) != 0).
Pt<ld> inter_retas(Pt<ld> a, Pt<ld> b, Pt<ld> c, Pt<ld> d) {
    ld t = cross(c - a, d - c) / cross(b - a, d - c);
    return a + (b - a) * t;
}

// Projeção de p na reta ab (a != b) e distâncias.
Pt<ld> projecao(Pt<ld> p, Pt<ld> a, Pt<ld> b) {
    Pt<ld> v = b - a;
    return a + v * (dot(p - a, v) / v.norm2());
}
ld dist_reta(Pt<ld> p, Pt<ld> a, Pt<ld> b) {
    return fabsl(cross(b - a, p - a)) / (b - a).len();
}
ld dist_segmento(Pt<ld> p, Pt<ld> a, Pt<ld> b) {
    if (a == b) return (p - a).len();
    Pt<ld> v = b - a;
    ld t = clamp(dot(p - a, v) / v.norm2(), (ld)0, (ld)1);  // ponto mais perto
    return (p - (a + v * t)).len();
}
