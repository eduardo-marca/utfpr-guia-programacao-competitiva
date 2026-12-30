#include "circulo-minimo.cpp"
int main() {
    mt19937 rng(15);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 12, c = 1 + rng() % 20;
        vector<Pt<ld>> p(n);
        for (auto& q : p) q = Pt<ld>((ld)(rng() % (2 * c + 1)) - c, (ld)(rng() % (2 * c + 1)) - c);
        Circ C = circulo_minimo(p);
        for (auto& q : p) assert((q - C.c).len() <= C.r + 1e-7);
        // força bruta: círculos por 1, 2 ou 3 pontos
        ld best = 1e18;
        auto testa = [&](Circ D) {
            for (auto& q : p) if ((q - D.c).len() > D.r + 1e-7) return;
            best = min(best, D.r);
        };
        for (int i = 0; i < n; i++) {
            testa({p[i], 0});
            for (int j = i + 1; j < n; j++) {
                testa({(p[i] + p[j]) / 2, (p[i] - p[j]).len() / 2});
                for (int k = j + 1; k < n; k++)
                    if (sgn(cross(p[j] - p[i], p[k] - p[i])) != 0) testa(circuncirculo(p[i], p[j], p[k]));
            }
        }
        assert(fabsl(C.r - best) < 1e-7);
    }
}
