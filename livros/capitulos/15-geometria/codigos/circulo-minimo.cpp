#include "circulos.cpp"
// Círculo mínimo envolvente: o menor círculo que contém todos os pontos
// (n >= 1). Algoritmo de Welzl na forma iterativa: com os pontos em
// ordem aleatória, o tempo esperado é O(n).
Circ circulo_minimo(vector<Pt<ld>> p) {
    shuffle(all(p), mt19937(20260513));
    auto fora = [](const Circ& C, Pt<ld> q) {
        return (q - C.c).len() > C.r * (1 + 1e-12) + EPS;
    };
    Circ C{p[0], 0};
    for (int i = 1; i < sz(p); i++)
        if (fora(C, p[i])) {              // p[i] está na borda do novo
            C = {p[i], 0};
            for (int j = 0; j < i; j++)
                if (fora(C, p[j])) {      // p[i] e p[j] na borda
                    C = {(p[i] + p[j]) / 2, (p[i] - p[j]).len() / 2};
                    for (int k = 0; k < j; k++)
                        if (fora(C, p[k]))    // três pontos na borda
                            C = circuncirculo(p[i], p[j], p[k]);
                }
        }
    return C;
}
