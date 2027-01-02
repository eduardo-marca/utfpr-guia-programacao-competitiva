#include "retas-planos.cpp"
mt19937 rng(15);
ld R() { return (ld)((int)(rng() % 2001) - 1000) / 100; }
V3 RV() { return V3(R(), R(), R()); }
bool perto(ld a, ld b, ld e = 1e-7) { return fabsl(a - b) < e * max((ld)1, max(fabsl(a), fabsl(b))); }
// mínimo de uma função convexa de uma variável
template<class F> ld tern(F f) {
    ld l = -1e4, h = 1e4;
    for (int i = 0; i < 200; i++) { ld a = (2 * l + h) / 3, b = (l + 2 * h) / 3; f(a) < f(b) ? h = b : l = a; }
    return f(l);
}
int main() {
    P3<ll> o(0, 0, 0), ex(1, 0, 0), ey(0, 1, 0), ez(0, 0, 1);
    assert(lado(o, ex, ey, ez) == 1 && lado(o, ey, ex, ez) == -1 && lado(o, ex, ey, P3<ll>(5, 7, 0)) == 0);
    // exemplo do texto: plano por (1,0,0), (0,2,0), (0,0,3)
    P3<ll> A(1, 0, 0), B(0, 2, 0), C(0, 0, 3), n = cross(B - A, C - A);
    assert(n.x == 6 && n.y == 3 && n.z == 2 && n.norm2() == 49 && dot(n, A) == 6 && lado(A, B, C, o) == -1);
    assert(misto(B - A, C - A, o - A) == -6);
    V3 a(1, 0, 0), nn(6, 3, 2), r;
    assert(perto(dist_plano(V3(), a, nn), 6.0L / 7));
    assert(reta_plano(V3(), V3(1, 1, 1), a, nn, r) && perto(r.x, 6.0L / 11) && perto(r.y, r.x) && perto(r.z, r.x));
    // limite de ll: coordenadas até 5e5
    for (int t = 0; t < 2000; t++) {
        auto c = [&]() { return (ll)(rng() % 2 ? 500000 : -500000); };
        P3<ll> p[4]; P3<__int128> q[4];
        for (int i = 0; i < 4; i++) { ll x = c(), y = c(), z = c(); p[i] = P3<ll>(x, y, z); q[i] = P3<__int128>(x, y, z); }
        assert((__int128)misto(p[1] - p[0], p[2] - p[0], p[3] - p[0]) == misto(q[1] - q[0], q[2] - q[0], q[3] - q[0]));
        assert(lado(p[0], p[1], p[2], p[3]) == lado(q[0], q[1], q[2], q[3]));
    }
    for (int t = 0; t < 2000; t++) {
        V3 p = RV(), a = RV(), d = RV(), n = RV(), b = RV(), m = RV(), v = RV();
        if (d.len() < 1 || n.len() < 1 || m.len() < 1 || v.len() < 1) continue;
        V3 h = projeta(p, a, n);
        assert(fabsl(dot(n, h - a)) < 1e-9 && perto((p - h).len(), dist_plano(p, a, n)));
        if (fabsl(dot(n, d)) > 0.1) {
            assert(reta_plano(p, d, a, n, r));
            assert(fabsl(dot(n, r - a)) < 1e-6 && dist_reta(r, p, d) < 1e-6);
        }
        V3 q, e;
        if (cross(n, m).len() > 1) {
            assert(plano_plano(a, n, b, m, q, e));
            for (ld k : {0.0L, 1.0L}) assert(fabsl(dot(n, q + e * k - a)) < 1e-6 && fabsl(dot(m, q + e * k - b)) < 1e-6);
        }
        assert(!plano_plano(a, n, b, n * 2, q, e) && !reta_plano(p, cross(n, m), a, n, r));
        assert(perto(dist_reta(p, a, d), tern([&](ld k) { return (a + d * k - p).len(); }), 1e-6));
        ld seg = 1e18;
        for (int i = 0; i <= 1000; i++) seg = min(seg, (a + (b - a) * (i / 1000.0L) - p).len());
        ld ds = dist_segmento(p, a, b);
        assert(ds <= seg + 1e-9 && seg - ds < 0.05);
        if (t < 200 && cross(d, v).len() > 5)
            assert(perto(dist_retas(a, d, b, v), tern([&](ld k) { return dist_reta(a + d * k, b, v); }), 1e-5));
        assert(perto(dist_retas(a, d, b, d * -3), dist_reta(b, a, d)));
        ld raio = (b - p).len() + 1;     // reta que passa por dentro
        auto x = reta_esfera(b, d, p, raio);
        assert(sz(x) == 2);
        for (V3 y : x) assert(perto((y - p).len(), raio) && dist_reta(y, b, d) < 1e-6);
        assert(reta_esfera(b, d, p, dist_reta(p, b, d) * 0.9L).empty() || dist_reta(p, b, d) < 0.01);
        ld ang = R() / 4;
        V3 g = gira(p, n, ang);
        assert(perto(g.len(), p.len()) && perto(dot(g, n), dot(p, n)));
        assert((gira(g, n, -ang) - p).len() < 1e-9);
    }
    assert(sz(reta_esfera(V3(-5, 1, 0), V3(1, 0, 0), V3(), 1)) == 1);
    assert((gira(V3(1, 0, 0), V3(0, 0, 2), acosl(0)) - V3(0, 1, 0)).len() < 1e-12);
    assert(perto(dist_segmento(V3(3, 4, 0), V3(), V3()), 5));
}
