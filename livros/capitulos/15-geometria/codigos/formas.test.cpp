#include "formas.cpp"
mt19937 rng(7);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
Pt<ld> L(Pt<ll> p) { return Pt<ld>(p.x, p.y); }
Reta<ld> L(Reta<ll> r) { return Reta<ld>(r.a, r.b, r.c); }
bool perto(ld a, ld b) { return fabsl(a - b) < 1e-7; }
int main() {
    // exemplo do texto: A = (-1, 5/2), B = (3, 1/2) -> x + 2y = 4
    Reta<ld> r = por_pontos(Pt<ld>(-1, 2.5), Pt<ld>(3, 0.5));
    Reta<ld> n = normalizada(r);
    assert(perto(n.a * 4, n.c) && perto(n.b * 4, 2 * n.c));
    ld m, k;
    assert(inclinacao(r, m, k) && perto(m, -0.5) && perto(k, 2));
    Pt<ld> p0 = ponto_da_reta(r);
    assert(perto(p0.x, 0.8) && perto(p0.y, 1.6));
    assert(perto(dist(r, Pt<ld>(0, 0)), 4 / sqrtl(5)));
    assert(!inclinacao(por_pontos(Pt<ld>(2, 0), Pt<ld>(2, 5)), m, k));
    for (int it = 0; it < 20000; it++) {
        Pt<ll> p(rnd(-50, 50), rnd(-50, 50)), q(rnd(-50, 50), rnd(-50, 50));
        if (p == q) continue;
        Reta<ll> s = por_pontos(p, q);
        assert(s.valor(p) == 0 && s.valor(q) == 0);
        Pt<ll> x(rnd(-50, 50), rnd(-50, 50));
        assert(s.lado(x) == ccw(p, q, x));        // > 0 à esquerda de p->q
        // canônica: igual para qualquer par de pontos da mesma reta
        Pt<ll> d = q - p, w = p + d * rnd(-3, 3);
        if (!(w == q)) {
            Reta<ll> c1 = canonica(s), c2 = canonica(por_pontos(q, w));
            assert(!(c1 < c2) && !(c2 < c1));
        }
        if (ccw(p, q, x) != 0) {                  // x fora: reta diferente
            Reta<ll> c1 = canonica(s), c2 = canonica(por_pontos(p, x));
            assert(c1 < c2 || c2 < c1);
        }
        // paralela, perpendicular e mediatriz (exatas com ll)
        Reta<ll> pa = paralela(s, x), pe = perpendicular(s, x);
        assert(pa.valor(x) == 0 && cross(pa.dir(), s.dir()) == 0);
        assert(pe.valor(x) == 0 && dot(pe.dir(), s.dir()) == 0);
        Reta<ll> me = mediatriz(p, q);
        assert(me.valor(p) == -me.valor(q));      // equidistante (com sinal)
        // interseção (comparada com a forma paramétrica)
        Pt<ll> u(rnd(-50, 50), rnd(-50, 50)), v(rnd(-50, 50), rnd(-50, 50));
        if (u == v) continue;
        Reta<ll> t = por_pontos(u, v);
        Pt<ld> z;
        bool tem = inter(L(s), L(t), z);
        assert(tem == (cross(q - p, v - u) != 0));
        if (tem) {
            ld tt = (ld)cross(u - p, v - u) / cross(q - p, v - u);
            Pt<ld> e = L(p) + L(q - p) * tt;
            assert(perto(z.x, e.x) && perto(z.y, e.y));
        }
        // reduzida, ida e volta; ponto da reta; distância
        Reta<ld> sl = L(s);
        if (inclinacao(sl, m, k)) {
            Reta<ld> b = por_inclinacao(m, k);
            assert(perto(b.valor(L(p)), 0) && perto(b.valor(L(q)), 0));
        }
        Pt<ld> f = ponto_da_reta(sl);
        assert(perto(sl.valor(f), 0) && perto(cross(f, sl.normal()), 0));
        ld dd = fabsl((ld)cross(q - p, x - p)) / (q - p).len();
        assert(perto(dist(sl, L(x)), dd));
        assert(perto(fabsl(normalizada(sl).valor(L(x))), dd));
    }
    // círculo pela equação geral
    Pt<ld> c; ld rr;
    assert(circulo_geral(-2, 4, -4, c, rr));      // (x-1)^2 + (y+2)^2 = 9
    assert(perto(c.x, 1) && perto(c.y, -2) && perto(rr, 3));
    assert(!circulo_geral(0, 0, 1, c, rr));       // x^2 + y^2 = -1
}
