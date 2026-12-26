// Fecho convexo (algoritmo de Andrew, "monotone chain"). O(n log n).
// Devolve os vértices em ordem anti-horária, a partir do menor (x, y),
// sem pontos repetidos nem colineares nas arestas. Requer ponto.cpp.
#include "ponto.cpp"

template<class T> vector<Pt<T>> fecho(vector<Pt<T>> p) {
    sort(all(p));
    p.erase(unique(all(p)), p.end());
    if (sz(p) <= 2) return p;
    vector<Pt<T>> h(2 * sz(p));
    int k = 0;
    for (int i = 0; i < sz(p); i++) {              // parte de baixo
        while (k >= 2 && ccw(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = sz(p) - 2, t = k + 1; i >= 0; i--) {  // parte de cima
        while (k >= t && ccw(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);                               // o 1º ponto se repete
    return h;
}
