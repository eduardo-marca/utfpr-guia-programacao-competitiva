#include "poligono.cpp"
int main() {
    mt19937 rng(151);
    for (int t = 0; t < 400; t++) {
        // polígono estrelado: pontos ordenados por ângulo em torno de (0,0)
        int n = 3 + rng() % 7;
        vector<Pt<ll>> p;
        set<pair<ll, ll>> usados;
        while (sz(p) < n) {
            ll x = (ll)(rng() % 21) - 10, y = (ll)(rng() % 21) - 10;
            if ((x == 0 && y == 0) || usados.count({x, y})) continue;
            usados.insert({x, y});
            p.push_back(Pt<ll>(x, y));
        }
        sort(all(p), [](Pt<ll> a, Pt<ll> b) { return atan2l(a.y, a.x) < atan2l(b.y, b.x); });
        bool ok = true;                               // ângulos distintos e < pi entre vizinhos
        for (int i = 0; i < n; i++) {
            Pt<ll> a = p[i], b = p[(i + 1) % n];
            if (cross(a, b) <= 0) ok = false;
        }
        if (!ok) continue;                            // (0,0) estritamente dentro
        assert(area2(p) > 0);
        // área por soma de triângulos com a origem = soma de cross
        ll A2 = 0;
        for (int i = 0; i < n; i++) A2 += cross(p[i], p[(i + 1) % n]);
        assert(area2(p) == A2);
        // Pick contra contagem direta
        ll I = 0, B = 0;
        for (ll x = -10; x <= 10; x++)
            for (ll y = -10; y <= 10; y++) {
                int r = em_poligono(p, Pt<ll>(x, y));
                I += r == 1, B += r == 0;
            }
        assert(B == pontos_borda(p) && I == pontos_interiores(p));
        assert(em_poligono(p, Pt<ll>(0, 0)) == 1);
        // horário dá a mesma classificação
        vector<Pt<ll>> q(p.rbegin(), p.rend());
        for (int k = 0; k < 50; k++) {
            Pt<ll> z((ll)(rng() % 25) - 12, (ll)(rng() % 25) - 12);
            assert(em_poligono(p, z) == em_poligono(q, z));
        }
    }
    // convexo: compara com o teste geral
    for (int t = 0; t < 400; t++) {
        int n = 3 + rng() % 8;
        vector<Pt<ll>> p;
        for (int i = 0; i < 30; i++) p.push_back(Pt<ll>((ll)(rng() % 21) - 10, (ll)(rng() % 21) - 10));
        // fecho por força bruta simples (Jarvis) sem colineares
        sort(all(p)); p.erase(unique(all(p)), p.end());
        vector<Pt<ll>> h;
        int start = 0, cur = 0;
        do {
            h.push_back(p[cur]);
            int nxt = (cur + 1) % sz(p);
            for (int i = 0; i < sz(p); i++) {
                int c = ccw(p[cur], p[nxt], p[i]);
                if (c < 0 || (c == 0 && (p[i] - p[cur]).norm2() > (p[nxt] - p[cur]).norm2())) nxt = i;
            }
            cur = nxt;
        } while (cur != start && sz(h) <= sz(p));
        if (sz(h) < 3) continue;
        (void)n;
        for (ll x = -11; x <= 11; x++)
            for (ll y = -11; y <= 11; y++)
                assert(em_convexo(h, Pt<ll>(x, y)) == em_poligono(h, Pt<ll>(x, y)));
        vector<Pt<ld>> hl;
        for (auto v : h) hl.push_back(Pt<ld>(v.x, v.y));
        // centroide de um convexo está dentro; e confere com triangulação
        Pt<ld> c = centroide(hl), s;
        ld at = 0;
        for (int i = 1; i + 1 < sz(hl); i++) {
            ld w = cross(hl[i] - hl[0], hl[i + 1] - hl[0]);
            s = s + (hl[0] + hl[i] + hl[i + 1]) / 3 * w, at += w;
        }
        s = s / at;
        assert(fabsl(c.x - s.x) < 1e-9 && fabsl(c.y - s.y) < 1e-9);
    }
}
