#include "ponto.cpp"
int main() {
    Pt<ll> a(1, 2), b(3, -1);
    assert((a + b) == Pt<ll>(4, 1) && (a - b) == Pt<ll>(-2, 3) && (a * 3) == Pt<ll>(3, 6));
    assert(dot(a, b) == 1 && cross(a, b) == -7 && a.norm2() == 5);
    assert(ccw(Pt<ll>(0, 0), Pt<ll>(1, 0), Pt<ll>(0, 1)) == 1);
    assert(ccw(Pt<ll>(0, 0), Pt<ll>(1, 0), Pt<ll>(0, -1)) == -1);
    assert(ccw(Pt<ll>(0, 0), Pt<ll>(1, 1), Pt<ll>(5, 5)) == 0);
    assert(a.perp() == Pt<ll>(-2, 1) && cross(a, a.perp()) > 0 && dot(a, a.perp()) == 0);
    const ld PI = acosl(-1);
    mt19937 rng(163);
    for (int t = 0; t < 10000; t++) {
        Pt<ld> p((ld)(rng() % 2001) / 100 - 10, (ld)(rng() % 2001) / 100 - 10);
        ld ang = (ld)(rng() % 10000) / 10000 * 2 * PI - PI;
        Pt<ld> q = rotaciona(p, ang);
        assert(fabsl(q.len() - p.len()) < 1e-9);
        if (p.len() > 1e-3) {
            ld d = angulo(p, q) - ang;
            while (d > PI) d -= 2 * PI;
            while (d < -PI) d += 2 * PI;
            assert(fabsl(d) < 1e-9);
        }
    }
    assert(Pt<ld>(1, 1) == Pt<ld>(1 + 1e-12, 1 - 1e-12) && !(Pt<ld>(1, 1) == Pt<ld>(1.001, 1)));
    assert(fabsl(Pt<ld>(3, 4).len() - 5) < 1e-12);
}
