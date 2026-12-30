#include "trig.cpp"
mt19937 rng(11);
ld rnd(ld a, ld b) { return uniform_real_distribution<ld>(a, b)(rng); }
bool perto(ld a, ld b, ld e = 1e-9) { return fabsl(a - b) < e; }
int main() {
    assert(!isnan(acos_seguro(1 + 1e-15)) && acos_seguro(1 + 1e-15) == 0);
    assert(perto(asin_seguro(-1 - 1e-15), -PI / 2));
    assert(sqrt_seguro(-1e-18) == 0);
    // normalização
    for (int it = 0; it < 100000; it++) {
        ld t = rnd(-100, 100);
        ld a = normaliza(t), d = normaliza_dif(t);
        assert(0 <= a && a < 2 * PI && -PI < d && d <= PI);
        assert(perto(sinl(a), sinl(t), 1e-12) && perto(cosl(a), cosl(t), 1e-12));
        assert(perto(sinl(d), sinl(t), 1e-12) && perto(cosl(d), cosl(t), 1e-12));
    }
    assert(normaliza(-1e-30) < 2 * PI);
    // ângulos entre vetores
    for (int it = 0; it < 100000; it++) {
        Pt<ld> u(rnd(-10, 10), rnd(-10, 10)), v(rnd(-10, 10), rnd(-10, 10));
        if (u.len() < 1e-3 || v.len() < 1e-3) continue;
        ld e = angulo_entre(u, v), c = angulo_ccw(u, v);
        assert(0 <= e && e <= PI && 0 <= c && c < 2 * PI);
        assert(perto(e, acos_seguro(dot(u, v) / u.len() / v.len()), 1e-6));
        assert(perto(e, min(c, 2 * PI - c), 1e-12));
        Pt<ld> w = rotaciona(u, c) * (v.len() / u.len());   // gira u até v
        assert(perto(w.x, v.x, 1e-9) && perto(w.y, v.y, 1e-9));
        // lei dos cossenos no triângulo O, u, v
        ld a = u.len(), b = v.len(), cc = (u - v).len();
        assert(perto(angulo_lados(a, b, cc), e, 1e-6));
    }
    // ângulo minúsculo: acos perde tudo, atan2 não
    Pt<ld> u(1, 0), v(1, 1e-10);
    assert(acosl(dot(u, v) / u.len() / v.len()) == 0);
    assert(perto(angulo_entre(u, v), 1e-10, 1e-20));
    // triângulo degenerado (arredondamento passaria de 1)
    assert(perto(angulo_lados(1, 2, 3), PI) && !isnan(angulo_lados(1, 2, 3)));
    // polares
    for (int it = 0; it < 1000; it++) {
        Pt<ld> p(rnd(-10, 10), rnd(-10, 10));
        auto [r, t] = para_polar(p);
        Pt<ld> q = de_polar(r, t);
        assert(perto(p.x, q.x) && perto(p.y, q.y) && -PI < t && t <= PI);
    }
    auto [r, t] = para_polar(Pt<ld>(-1, -1));      // atan(y/x) daria pi/4
    assert(perto(t, -3 * PI / 4) && perto(r, sqrtl(2)));
}
