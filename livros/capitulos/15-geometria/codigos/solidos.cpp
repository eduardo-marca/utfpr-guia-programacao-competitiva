// Volumes e distância sobre a esfera.
#include "ponto3d.cpp"

// 6 x volume de um poliedro fechado. Cada face é um triângulo {i, j, k}
// de índices de p, em sentido anti-horário para quem olha de fora.
template<class T>
T volume6(const vector<P3<T>>& p, const vector<array<int, 3>>& faces) {
    T s = 0;
    for (auto [i, j, k] : faces) s += misto(p[i], p[j], p[k]);
    return s;
}

// Caixas com lados paralelos aos eixos, de lo até hi: volume em comum.
struct Caixa { P3<ll> lo, hi; };
ll volume_comum(Caixa a, Caixa b) {
    ll x = min(a.hi.x, b.hi.x) - max(a.lo.x, b.lo.x);
    ll y = min(a.hi.y, b.hi.y) - max(a.lo.y, b.lo.y);
    ll z = min(a.hi.z, b.hi.z) - max(a.lo.z, b.lo.z);
    return max(x, 0LL) * max(y, 0LL) * max(z, 0LL);
}

// Menor caminho pela superfície de uma esfera de raio r, entre pontos
// dados por latitude e longitude em graus.
ld dist_esfera(ld lat1, ld lon1, ld lat2, ld lon2, ld r) {
    auto ponto = [](ld lat, ld lon) {
        ld g = acosl(-1) / 180;
        return P3<ld>(cosl(lat * g) * cosl(lon * g),
                      cosl(lat * g) * sinl(lon * g), sinl(lat * g));
    };
    P3<ld> a = ponto(lat1, lon1), b = ponto(lat2, lon2);
    return r * atan2l(cross(a, b).len(), dot(a, b));
}
