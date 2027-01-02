// Ponto/vetor 3D. T = ll: contas exatas com coordenadas até 5e5 em módulo
// (acima disso, T = __int128). T = ld: comparações com EPS.
#include "ponto.cpp"  // EPS e sgn

template<class T> struct P3 {
    T x, y, z;
    P3(T x = 0, T y = 0, T z = 0) : x(x), y(y), z(z) {}
    P3 operator+(P3 o) const { return P3(x + o.x, y + o.y, z + o.z); }
    P3 operator-(P3 o) const { return P3(x - o.x, y - o.y, z - o.z); }
    P3 operator*(T k) const { return P3(x * k, y * k, z * k); }
    P3 operator/(T k) const { return P3(x / k, y / k, z / k); }
    T norm2() const { return x * x + y * y + z * z; }
    ld len() const { return sqrtl((ld)norm2()); }
};
template<class T> T dot(P3<T> a, P3<T> b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
template<class T> P3<T> cross(P3<T> a, P3<T> b) {   // perpendicular a a e b
    return P3<T>(a.y * b.z - a.z * b.y,
                 a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
}
// Produto misto: volume (com sinal) do paralelepípedo de arestas a, b, c.
template<class T> T misto(P3<T> a, P3<T> b, P3<T> c) {
    return dot(cross(a, b), c);
}

// De que lado do plano abc está d: 1 se é o lado de onde a, b, c são
// vistos em sentido anti-horário, -1 se é o outro, 0 se está no plano.
template<class T> int lado(P3<T> a, P3<T> b, P3<T> c, P3<T> d) {
    return sgn(misto(b - a, c - a, d - a));
}
