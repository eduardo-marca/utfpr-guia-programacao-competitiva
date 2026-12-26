// Reta na forma geral a*x + b*y = c, com (a, b) != (0, 0): (a, b) é um
// vetor normal e (b, -a) um vetor diretor. Conversões entre as formas
// (dois pontos, ponto e direção, reduzida, normal), interseção, distância,
// paralela, perpendicular, mediatriz, forma canônica inteira e círculo
// pela equação geral. Requer ponto.cpp. Com T = ll, tudo que não divide é
// exato.
#include "ponto.cpp"

template<class T> struct Reta {
    T a, b, c;
    Reta(T a = 0, T b = 0, T c = 0) : a(a), b(b), c(c) {}
    Pt<T> dir() const { return Pt<T>(b, -a); }
    Pt<T> normal() const { return Pt<T>(a, b); }
    // a*x + b*y - c: zero na reta, positivo à esquerda de dir()
    T valor(Pt<T> p) const { return a * p.x + b * p.y - c; }
    int lado(Pt<T> p) const { return sgn(valor(p)); }
    bool operator<(const Reta& o) const {
        return tie(a, b, c) < tie(o.a, o.b, o.c);
    }
};
// Ponto p e direção v != 0 (forma paramétrica p + t*v); dois pontos.
template<class T> Reta<T> por_direcao(Pt<T> p, Pt<T> v) {
    return Reta<T>(-v.y, v.x, cross(v, p));
}
template<class T> Reta<T> por_pontos(Pt<T> p, Pt<T> q) {
    return por_direcao(p, q - p);
}
// Forma reduzida y = m*x + k, e de volta (falha se a reta é vertical).
Reta<ld> por_inclinacao(ld m, ld k) { return Reta<ld>(m, -1, -k); }
bool inclinacao(Reta<ld> r, ld& m, ld& k) {
    if (sgn(r.b) == 0) return false;
    m = -r.a / r.b, k = r.c / r.b;
    return true;
}
// Ponto da reta mais próximo da origem (com dir(), dá a paramétrica).
Pt<ld> ponto_da_reta(Reta<ld> r) {
    ld n2 = r.a * r.a + r.b * r.b;
    return Pt<ld>(r.a * r.c / n2, r.b * r.c / n2);
}
// Forma normal: a^2 + b^2 = 1, e valor(p) vira a distância com sinal.
Reta<ld> normalizada(Reta<ld> r) {
    ld n = sqrtl(r.a * r.a + r.b * r.b);
    return Reta<ld>(r.a / n, r.b / n, r.c / n);
}
ld dist(Reta<ld> r, Pt<ld> p) {
    return fabsl(r.valor(p)) / sqrtl(r.a * r.a + r.b * r.b);
}
// Interseção pela regra de Cramer; falso se as retas são paralelas.
bool inter(Reta<ld> r, Reta<ld> s, Pt<ld>& p) {
    ld det = r.a * s.b - s.a * r.b;
    if (sgn(det) == 0) return false;
    p = Pt<ld>((r.c * s.b - s.c * r.b) / det, (r.a * s.c - s.a * r.c) / det);
    return true;
}
// Paralela e perpendicular a r por p; mediatriz do segmento pq.
template<class T> Reta<T> paralela(Reta<T> r, Pt<T> p) {
    return Reta<T>(r.a, r.b, r.a * p.x + r.b * p.y);
}
template<class T> Reta<T> perpendicular(Reta<T> r, Pt<T> p) {
    return por_direcao(p, r.normal());
}
template<class T> Reta<T> mediatriz(Pt<T> p, Pt<T> q) {
    Pt<T> d = q - p;                         // 2 d.X = |q|^2 - |p|^2
    return Reta<T>(2 * d.x, 2 * d.y, q.norm2() - p.norm2());
}
// Forma canônica (inteira): mesma reta <=> mesmos (a, b, c).
Reta<ll> canonica(Reta<ll> r) {
    ll g = gcd(gcd(abs(r.a), abs(r.b)), abs(r.c));
    r.a /= g, r.b /= g, r.c /= g;
    if (r.a < 0 || (r.a == 0 && r.b < 0)) r.a = -r.a, r.b = -r.b, r.c = -r.c;
    return r;
}
// Círculo x^2 + y^2 + D*x + E*y + F = 0: centro e raio (falso se r <= 0).
bool circulo_geral(ld D, ld E, ld F, Pt<ld>& c, ld& r) {
    c = Pt<ld>(-D / 2, -E / 2);
    ld r2 = c.norm2() - F;
    if (r2 <= EPS) return false;
    r = sqrtl(r2);
    return true;
}
