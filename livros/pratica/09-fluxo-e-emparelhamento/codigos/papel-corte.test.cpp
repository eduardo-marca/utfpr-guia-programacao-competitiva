// Confere o exercício de papel "papel-corte".
// Cole aqui o Dinic da apostila (dinic.cpp):
#include "capitulos/09-fluxo-e-emparelhamento/codigos/dinic.cpp"

int main() {
    // s=0, a=1, b=2, c=3, t=4
    Dinic d(5);
    vector<array<int, 3>> ar = {{0, 1, 3}, {0, 2, 2}, {1, 2, 1}, {1, 3, 3},
                                {2, 3, 1}, {2, 4, 2}, {3, 4, 2}};
    for (auto [u, v, c] : ar) d.add(u, v, c);
    assert(d.maxflow(0, 4) == 4);
    vector<bool> S = d.lado_s(0);
    // lado S = {s, a, b, c}? confere e soma o corte
    ll corte = 0;
    for (auto [u, v, c] : ar)
        if (S[u] && !S[v]) corte += c;
    assert(corte == 4);
    assert(S[0] && S[1] && S[2] && S[3] && !S[4]);
    // (c) corte {s} x resto = 5, corte {s,a,b,c} x {t} = 4
}
