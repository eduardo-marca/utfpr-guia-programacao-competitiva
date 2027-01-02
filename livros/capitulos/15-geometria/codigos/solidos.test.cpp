#include "solidos.cpp"
int main() {
    mt19937 rng(3);
    // cubo de lado 2 em posições quaisquer: 6 x 8 = 48
    for (int t = 0; t < 100; t++) {
        P3<ll> o((int)(rng() % 200) - 100, (int)(rng() % 200) - 100, (int)(rng() % 200) - 100);
        vector<P3<ll>> p;
        for (int i = 0; i < 8; i++) p.push_back(o + P3<ll>(i & 1, i >> 1 & 1, i >> 2) * 2);
        vector<array<int, 3>> f;
        auto quad = [&](int a, int b, int c, int d) { f.push_back({a, b, c}); f.push_back({a, c, d}); };
        quad(0, 2, 3, 1); quad(4, 5, 7, 6); quad(0, 1, 5, 4); quad(2, 6, 7, 3); quad(0, 4, 6, 2); quad(1, 3, 7, 5);
        assert(volume6(p, f) == 48);
    }
    // tetraedro do texto: (0,0,0), (1,0,0), (0,2,0), (0,0,3): volume 1
    vector<P3<ll>> q = {{0, 0, 0}, {1, 0, 0}, {0, 2, 0}, {0, 0, 3}};
    assert(volume6(q, {{0, 2, 1}, {0, 1, 3}, {0, 3, 2}, {1, 2, 3}}) == 6);
    for (int t = 0; t < 2000; t++) {
        auto cx = [&]() {
            ll v[6];
            for (int i = 0; i < 3; i++) { v[i] = rng() % 6; v[i + 3] = v[i] + 1 + rng() % 4; }
            return Caixa{{v[0], v[1], v[2]}, {v[3], v[4], v[5]}};
        };
        Caixa a = cx(), b = cx();
        ll c = 0;
        auto em = [](Caixa k, int x, int y, int z) { return k.lo.x <= x && x < k.hi.x && k.lo.y <= y && y < k.hi.y && k.lo.z <= z && z < k.hi.z; };
        for (int x = 0; x < 10; x++) for (int y = 0; y < 10; y++) for (int z = 0; z < 10; z++) c += em(a, x, y, z) && em(b, x, y, z);
        assert(volume_comum(a, b) == c);
    }
    assert(volume_comum({{0, 0, 0}, {4, 5, 6}}, {{2, 3, 4}, {5, 6, 7}}) == 8);    // ABC 361 B, exemplo 1
    const ld PI = acosl(-1);
    assert(fabsl(dist_esfera(0, 0, 0, 90, 1) - PI / 2) < 1e-12);
    assert(fabsl(dist_esfera(90, 0, -90, 50, 1) - PI) < 1e-12);
    for (int t = 0; t < 1000; t++) {    // contra a fórmula de haversine
        ld g = PI / 180, a = (int)(rng() % 181) - 90, b = (int)(rng() % 361) - 180, c = (int)(rng() % 181) - 90, d = (int)(rng() % 361) - 180;
        ld h = powl(sinl((c - a) * g / 2), 2) + cosl(a * g) * cosl(c * g) * powl(sinl((d - b) * g / 2), 2);
        assert(fabsl(dist_esfera(a, b, c, d, 1) - 2 * asinl(sqrtl(min((ld)1, h)))) < 1e-8);
    }
    ld sp = dist_esfera(-23.55, -46.63, -25.43, -49.27, 6371);    // São Paulo a Curitiba
    assert(fabsl(sp - 339) < 2);
}
