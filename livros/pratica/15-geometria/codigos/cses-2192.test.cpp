// Compara com outra forma de decidir: polígonos ortogonais (em escada)
// numa grade pequena, em que dentro/fora/borda é conhecido pela
// construção, e com o exemplo do texto (vértice na altura do ponto).
#include "scripts/teste_solucao.hpp"
#include "cses-2192.cpp"
#undef main

int main() {
    assert(roda("4 3\n1 1\n4 2\n3 5\n1 4\n2 3\n3 1\n1 3\n") ==
           "INSIDE\nOUTSIDE\nBOUNDARY\n");
    // texto: o raio de (2, 2) passa pelo vértice (4, 2) do triângulo
    // (0,0), (4,2), (0,4): conta uma vez só
    assert(roda("3 1\n0 0\n4 2\n0 4\n2 2\n") == "INSIDE\n");
    assert(roda("3 1\n0 0\n4 2\n0 4\n5 2\n") == "OUTSIDE\n");
    // histograma: colunas x em [i, i+1] com altura h[i] (polígono
    // ortogonal); pontos de coordenadas inteiras
    mt19937 rng(2192);
    for (int t = 0; t < 500; t++) {
        int w = rng() % 5 + 1;
        vi h(w);
        for (int& x : h) x = rng() % 4 + 1;
        vector<pll> v = {{0, 0}, {w, 0}};
        for (int i = w - 1; i >= 0; i--) {
            v.push_back({i + 1, h[i]});
            v.push_back({i, h[i]});
        }
        // tira vértices repetidos/colineares consecutivos é opcional
        string in = to_string(sz(v)) + " ";
        string pts, esp;
        int m = 0;
        for (int x = -1; x <= w + 1; x++)
            for (int y = -1; y <= 6; y++) {
                m++;
                pts += to_string(x) + " " + to_string(y) + "\n";
                // borda: base, topo de alguma coluna, ou lado vertical
                auto alt = [&](int i) { return i >= 0 && i < w ? h[i] : 0; };
                bool borda = false, dentro = false;
                if (y == 0 && x >= 0 && x <= w) borda = true;
                for (int i = 0; i < w; i++)
                    if (y == h[i] && x >= i && x <= i + 1) borda = true;
                if (x >= 0 && x <= w) {
                    int lo = min(alt(x - 1), alt(x)), hi = max(alt(x - 1), alt(x));
                    if (y >= lo && y <= hi) borda = true;
                }
                if (!borda && x > 0 && x < w && y > 0 && y < min(alt(x - 1), alt(x)))
                    dentro = true;
                if (!borda && x > 0 && x < w && y > 0 && y < max(alt(x - 1), alt(x)))
                    dentro = true;   // pontos inteiros não caem no meio da coluna
                esp += borda ? "BOUNDARY\n" : dentro ? "INSIDE\n" : "OUTSIDE\n";
            }
        in += to_string(m) + "\n";
        for (auto [x, y] : v) in += to_string(x) + " " + to_string(y) + "\n";
        assert(roda(in + pts) == esp);
    }
}
