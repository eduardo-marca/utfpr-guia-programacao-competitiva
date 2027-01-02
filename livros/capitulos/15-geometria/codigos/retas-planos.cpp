// Retas, planos e esferas em 3D, em ponto flutuante. Reta: ponto p e
// direção d != 0. Plano: ponto a e normal n != 0. Tudo em O(1).
#include "ponto3d.cpp"
using V3 = P3<ld>;

V3 projeta(V3 p, V3 a, V3 n) {          // pé da perpendicular ao plano
    return p - n * (dot(n, p - a) / n.norm2());
}
ld dist_plano(V3 p, V3 a, V3 n) { return fabsl(dot(n, p - a)) / n.len(); }

// Reta x plano. false se são paralelos (ou se a reta está no plano).
bool reta_plano(V3 p, V3 d, V3 a, V3 n, V3& r) {
    ld den = dot(n, d);
    if (fabsl(den) <= EPS * n.len() * d.len()) return false;
    r = p + d * (dot(n, a - p) / den);
    return true;
}

// Plano x plano: reta (p, d) comum. false se são paralelos.
bool plano_plano(V3 a, V3 n, V3 b, V3 m, V3& p, V3& d) {
    d = cross(n, m);
    if (d.len() <= EPS * n.len() * m.len()) return false;
    p = a + cross(d, n) * (dot(m, b - a) / d.norm2());
    return true;
}

ld dist_reta(V3 p, V3 a, V3 d) { return cross(d, p - a).len() / d.len(); }

ld dist_segmento(V3 p, V3 a, V3 b) {    // a == b é permitido
    V3 d = b - a;
    ld t = d.norm2() > 0 ? dot(p - a, d) / d.norm2() : 0;
    t = max((ld)0, min((ld)1, t));      // prende o pé no segmento
    return (p - (a + d * t)).len();
}

ld dist_retas(V3 a, V3 u, V3 b, V3 v) {
    V3 n = cross(u, v);                 // perpendicular às duas
    if (n.len() <= EPS * u.len() * v.len()) return dist_reta(b, a, u);
    return fabsl(dot(n, b - a)) / n.len();
}

// Pontos comuns à reta (p, d) e à esfera de centro c e raio r: 0, 1 ou 2.
vector<V3> reta_esfera(V3 p, V3 d, V3 c, ld r) {
    V3 h = p + d * (dot(c - p, d) / d.norm2());   // o mais perto de c
    ld k = r * r - (h - c).norm2();
    if (sgn(k) < 0) return {};
    if (sgn(k) == 0) return {h};
    V3 e = d * (sqrtl(k) / d.len());
    return {h - e, h + e};
}

// Gira p por ang radianos em torno do eixo que sai da origem na direção
// de u (regra da mão direita). Fórmula de Rodrigues.
V3 gira(V3 p, V3 u, ld ang) {
    u = u / u.len();
    return p * cosl(ang) + cross(u, p) * sinl(ang)
         + u * (dot(u, p) * (1 - cosl(ang)));
}
