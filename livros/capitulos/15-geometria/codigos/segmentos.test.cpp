#include "segmentos.cpp"
// referência exata: resolve a + t(b-a) = c + u(d-c) com frações
bool inter_ref(Pt<ll> a, Pt<ll> b, Pt<ll> c, Pt<ll> d) {
    Pt<ll> r = b - a, s = d - c, w = c - a;
    ll den = cross(r, s);
    if (den != 0) {
        ll tn = cross(w, s), un = cross(w, r);       // t = tn/den, u = un/den
        if (den < 0) den = -den, tn = -tn, un = -un;
        return 0 <= tn && tn <= den && 0 <= un && un <= den;
    }
    if (cross(w, r) != 0) return false;              // paralelas distintas
    // colineares (ou degenerados): compara projeções num eixo
    auto pontos_iguais = [](Pt<ll> p, Pt<ll> q) { return p.x == q.x && p.y == q.y; };
    if (pontos_iguais(a, b) && pontos_iguais(c, d)) return pontos_iguais(a, c);
    if (pontos_iguais(a, b)) swap(a, c), swap(b, d);
    // agora a != b; c e d estão na reta ab
    Pt<ll> v = b - a;
    ll t1 = dot(c - a, v), t2 = dot(d - a, v), L = dot(v, v);
    if (pontos_iguais(c, d)) return 0 <= t1 && t1 <= L && cross(v, c - a) == 0;
    return max(min(t1, t2), 0LL) <= min(max(t1, t2), L);
}
int main() {
    mt19937 rng(149);
    auto R = [&](int k) { return (ll)(rng() % (2 * k + 1)) - k; };
    for (int t = 0; t < 200000; t++) {
        int k = t % 3 == 0 ? 2 : 6;
        Pt<ll> a(R(k), R(k)), b(R(k), R(k)), c(R(k), R(k)), d(R(k), R(k));
        assert(intersectam(a, b, c, d) == inter_ref(a, b, c, d));
        assert(intersectam(a, b, c, d) == intersectam(c, d, b, a));
    }
    for (int t = 0; t < 2000; t++) {
        Pt<ld> a(R(10), R(10)), b(R(10), R(10)), c(R(10), R(10)), d(R(10), R(10)), p(R(10), R(10));
        if (a == b) continue;
        Pt<ld> pr = projecao(p, a, b);
        assert(fabsl(dot(p - pr, b - a)) < 1e-9 && ccw(a, b, pr) == 0);
        assert(fabsl(dist_reta(p, a, b) - (p - pr).len()) < 1e-9);
        ld best = 1e18;                              // amostragem do segmento
        for (int i = 0; i <= 20000; i++) best = min(best, (p - (a + (b - a) * ((ld)i / 20000))).len());
        assert(fabsl(dist_segmento(p, a, b) - best) < 1e-3);
        if (sgn(cross(b - a, d - c)) != 0) {
            Pt<ld> x = inter_retas(a, b, c, d);
            assert(fabsl(cross(b - a, x - a)) < 1e-7 && fabsl(cross(d - c, x - c)) < 1e-7);
        }
    }
    assert(no_segmento(Pt<ll>(1, 1), Pt<ll>(0, 0), Pt<ll>(2, 2)));
    assert(!no_segmento(Pt<ll>(3, 3), Pt<ll>(0, 0), Pt<ll>(2, 2)));
}
