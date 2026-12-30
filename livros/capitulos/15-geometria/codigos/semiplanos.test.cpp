#include "semiplanos.cpp"
// força bruta: recorta a caixa por cada semiplano (Sutherland-Hodgman)
vector<Pt<ld>> recorta(vector<Pt<ld>> pol, const Semiplano& s) {
    vector<Pt<ld>> r;
    for (int i = 0; i < sz(pol); i++) {
        Pt<ld> a = pol[i], b = pol[(i + 1) % sz(pol)];
        ld fa = cross(s.d, a - s.p), fb = cross(s.d, b - s.p);
        if (fa >= 0) r.push_back(a);
        if ((fa > 0 && fb < 0) || (fa < 0 && fb > 0)) r.push_back(inter_retas(a, b, s.p, s.p + s.d));
    }
    return r;
}
ld area(const vector<Pt<ld>>& p) {
    ld a = 0;
    for (int i = 0; i < sz(p); i++) a += cross(p[i], p[(i + 1) % sz(p)]);
    return a / 2;
}
int main() {
    mt19937 rng(16);
    const ld M = 1000;
    for (int t = 0; t < 3000; t++) {
        vector<Semiplano> h = {Semiplano({-M, -M}, {M, -M}), Semiplano({M, -M}, {M, M}),
                               Semiplano({M, M}, {-M, M}), Semiplano({-M, M}, {-M, -M})};
        int n = rng() % 8;
        int c = 1 + rng() % 10;
        for (int i = 0; i < n; i++) {
            Pt<ld> a((ld)(rng() % (2 * c + 1)) - c, (ld)(rng() % (2 * c + 1)) - c), b = a;
            while (b == a) b = Pt<ld>((ld)(rng() % (2 * c + 1)) - c, (ld)(rng() % (2 * c + 1)) - c);
            h.push_back(Semiplano(a, b));
        }
        vector<Pt<ld>> pol = {{-M, -M}, {M, -M}, {M, M}, {-M, M}};
        for (auto& s : h) pol = recorta(pol, s);
        ld e = sz(pol) >= 3 ? area(pol) : 0;
        vector<Pt<ld>> r = semiplanos(h);
        ld a = sz(r) >= 3 ? area(r) : 0;
        assert(fabsl(a - e) < 1e-6 * max((ld)1, e));
        for (auto& q : r) for (auto& s : h) assert(cross(s.d, q - s.p) > -1e-6);
        if (e > 1e-6) assert(sz(r) >= 3);
    }
}
