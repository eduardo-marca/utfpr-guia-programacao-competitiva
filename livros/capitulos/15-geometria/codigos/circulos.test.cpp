#include "circulos.cpp"
int main() {
    mt19937 rng(307);
    auto r = [&]() { return (ld)((int)(rng() % 2001) - 1000) / 100; };
    auto no_circ = [](Circ C, Pt<ld> p) { return fabsl((p - C.c).len() - C.r) < 1e-6; };
    for (int t = 0; t < 5000; t++) {
        Circ A{{r(), r()}, fabsl(r()) + 0.1L}, B{{r(), r()}, fabsl(r()) + 0.1L};
        Pt<ld> a(r(), r()), b(r(), r());
        if ((b - a).len() < 1e-3) continue;
        auto pr = inter_reta(A, a, b);
        ld dist = fabsl(cross(b - a, A.c - a)) / (b - a).len();
        assert((int)pr.size() == (dist < A.r - 1e-9 ? 2 : dist > A.r + 1e-9 ? 0 : (int)pr.size()));
        for (auto& p : pr) assert(no_circ(A, p) && fabsl(cross(b - a, p - a)) < 1e-6);
        auto pc = inter_circulos(A, B);
        ld d = (A.c - B.c).len();
        if (d > A.r + B.r + 1e-9 || d < fabsl(A.r - B.r) - 1e-9) assert(pc.empty());
        else if (d < A.r + B.r - 1e-9 && d > fabsl(A.r - B.r) + 1e-9) assert(pc.size() == 2);
        for (auto& p : pc) assert(no_circ(A, p) && no_circ(B, p));
        auto tg = tangentes(A, a);
        if ((a - A.c).len() > A.r + 1e-6) {
            assert(tg.size() == 2);
            for (auto& p : tg) assert(no_circ(A, p) && fabsl(dot(p - A.c, a - p)) < 1e-6);
        }
        Pt<ld> c(r(), r());
        if (fabsl(cross(b - a, c - a)) > 1e-2) {
            Circ K = circuncirculo(a, b, c);
            assert(no_circ(K, a) && no_circ(K, b) && no_circ(K, c));
        }
    }
}
