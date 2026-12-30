// Círculos (ponto flutuante). Requer ponto.cpp.
#include "ponto.cpp"

struct Circ { Pt<ld> c; ld r; };

// Interseção do círculo com a RETA ab (a != b): 0, 1 ou 2 pontos.
vector<Pt<ld>> inter_reta(Circ C, Pt<ld> a, Pt<ld> b) {
    Pt<ld> v = b - a;
    Pt<ld> p = a + v * (dot(C.c - a, v) / v.norm2());  // projeção do centro
    ld h2 = C.r * C.r - (C.c - p).norm2();
    if (h2 < -EPS) return {};
    if (h2 < EPS) return {p};                   // tangente
    Pt<ld> w = v * (sqrtl(h2) / v.len());
    return {p - w, p + w};
}

// Interseção de dois círculos: 0, 1 ou 2 pontos (círculos iguais: vazio).
vector<Pt<ld>> inter_circulos(Circ A, Circ B) {
    Pt<ld> v = B.c - A.c;
    ld d = v.len();
    if (d < EPS) return {};                     // concêntricos
    if (d > A.r + B.r + EPS || d < fabsl(A.r - B.r) - EPS) return {};
    ld a = (A.r * A.r - B.r * B.r + d * d) / (2 * d);   // de A.c até a corda
    ld h2 = max((ld)0, A.r * A.r - a * a);
    Pt<ld> p = A.c + v * (a / d);
    if (h2 < EPS) return {p};
    Pt<ld> w = v.perp() * (sqrtl(h2) / d);
    return {p - w, p + w};
}

// Pontos de tangência das retas tangentes por p (fora do círculo): são a
// interseção com o círculo de centro p e raio sqrt(|p - c|^2 - r^2).
vector<Pt<ld>> tangentes(Circ C, Pt<ld> p) {
    ld d2 = (p - C.c).norm2();
    if (d2 < C.r * C.r - EPS) return {};        // p dentro do círculo
    return inter_circulos(C, {p, sqrtl(max((ld)0, d2 - C.r * C.r))});
}

// Círculo pelos três pontos (não colineares): o circuncírculo.
Circ circuncirculo(Pt<ld> a, Pt<ld> b, Pt<ld> c) {
    Pt<ld> u = b - a, v = c - a;
    ld d = 2 * cross(u, v);
    Pt<ld> o = Pt<ld>(v.y * u.norm2() - u.y * v.norm2(),
                      u.x * v.norm2() - v.x * u.norm2()) / d;
    return {a + o, o.len()};
}
