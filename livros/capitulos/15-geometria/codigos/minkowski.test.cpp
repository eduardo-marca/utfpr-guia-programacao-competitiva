#include "minkowski.cpp"
// Fecho próprio: fecho.cpp e minkowski.cpp incluiriam ponto.cpp duas vezes.
vector<Pt<ll>> fecho(vector<Pt<ll>> p) {
    sort(all(p));
    p.erase(unique(all(p)), p.end());
    if (sz(p) < 3) return p;
    vector<Pt<ll>> h;
    for (int parte = 0; parte < 2; parte++) {
        int base = sz(h);
        for (auto a : p) {
            while (sz(h) >= base + 2 && ccw(h[sz(h) - 2], h.back(), a) <= 0) h.pop_back();
            h.push_back(a);
        }
        h.pop_back(), reverse(all(p));
    }
    return h;
}
ld ponto_seg(Pt<ll> a, Pt<ll> b, Pt<ll> q) {
    Pt<ll> v = b - a;
    ll t = dot(q - a, v);
    if (t <= 0) return (q - a).len();
    if (t >= v.norm2()) return (q - b).len();
    return llabs(cross(v, q - a)) / v.len();
}
bool contem(const vector<Pt<ll>>& p, Pt<ll> q) {
    if (sz(p) < 3) return false;
    for (int i = 0; i < sz(p); i++) if (ccw(p[i], p[(i + 1) % sz(p)], q) < 0) return false;
    return true;
}
int main() {
    // figura do texto: triângulo + quadrado
    assert(sz(minkowski<ll>({{0, 0}, {2, 0}, {0, 2}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}})) == 5);
    mt19937 rng(13);
    auto conjunto = [&]() {
        int n = rng() % 7 + 1, R = rng() % 6 + 1;
        vector<Pt<ll>> p(n);
        for (auto& a : p) a = Pt<ll>((int)(rng() % (2 * R + 1)) - R, (int)(rng() % (2 * R + 1)) - R);
        return fecho(p);
    };
    for (int t = 0; t < 20000; t++) {
        auto p = conjunto(), q = conjunto();
        vector<Pt<ll>> todos;
        for (auto a : p) for (auto b : q) todos.push_back(a + b);
        auto esp = fecho(todos), r = minkowski(p, q);
        assert(sz(r) == sz(esp));
        rotate(r.begin(), min_element(all(r)), r.end());
        assert(r == esp);
        Pt<ll> desl(rng() % 12, rng() % 12);
        for (auto& a : q) a = a + desl;
        ld d = 1e18L;                    // força bruta: vértices x arestas
        bool toca = contem(p, q[0]) || contem(q, p[0]);
        for (int i = 0; i < sz(p); i++) for (int j = 0; j < sz(q); j++) {
            Pt<ll> a = p[i], b = p[(i + 1) % sz(p)], e = q[j], f = q[(j + 1) % sz(q)];
            d = min({d, ponto_seg(a, b, e), ponto_seg(e, f, a)});
            if (ccw(a, b, e) * ccw(a, b, f) < 0 && ccw(e, f, a) * ccw(e, f, b) < 0) toca = true;
        }
        if (toca) d = 0;
        assert(fabsl(d - distancia_convexos(p, q)) < 1e-9);
    }
}
