// Ponto/vetor 2D. Use T = ll (coordenadas inteiras: contas exatas) ou
// T = ld (ponto flutuante: comparações com tolerância EPS).
const ld EPS = 1e-9;
template<class T> int sgn(T x) { return (x > EPS) - (x < -EPS); }

template<class T> struct Pt {
    T x, y;
    Pt(T x = 0, T y = 0) : x(x), y(y) {}
    Pt operator+(Pt o) const { return Pt(x + o.x, y + o.y); }
    Pt operator-(Pt o) const { return Pt(x - o.x, y - o.y); }
    Pt operator*(T k) const { return Pt(x * k, y * k); }
    Pt operator/(T k) const { return Pt(x / k, y / k); }
    bool operator<(Pt o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(Pt o) const { return sgn(x - o.x) == 0 && sgn(y - o.y) == 0; }
    T norm2() const { return x * x + y * y; }      // |v|^2, exato com ll
    ld len() const { return sqrtl((ld)norm2()); }  // |v|
    Pt perp() const { return Pt(-y, x); }          // gira 90 graus (anti-hor.)
};
template<class T> T dot(Pt<T> a, Pt<T> b) { return a.x * b.x + a.y * b.y; }
template<class T> T cross(Pt<T> a, Pt<T> b) { return a.x * b.y - a.y * b.x; }

// Orientação de c em relação à reta orientada a -> b:
// 1 = à esquerda (anti-horário), -1 = à direita (horário), 0 = colinear.
template<class T> int ccw(Pt<T> a, Pt<T> b, Pt<T> c) {
    return sgn(cross(b - a, c - a));
}

// Só para ponto flutuante: rotação por ang radianos (anti-horário) e
// ângulo orientado de a até b, em (-pi, pi].
Pt<ld> rotaciona(Pt<ld> p, ld ang) {
    return Pt<ld>(p.x * cosl(ang) - p.y * sinl(ang),
                  p.x * sinl(ang) + p.y * cosl(ang));
}
ld angulo(Pt<ld> a, Pt<ld> b) { return atan2l(cross(a, b), dot(a, b)); }
