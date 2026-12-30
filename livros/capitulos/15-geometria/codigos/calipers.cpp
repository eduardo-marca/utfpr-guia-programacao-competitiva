// Rotating calipers sobre o fecho convexo. Coordenadas inteiras.
// Requer o fecho convexo (fecho.cpp, que inclui ponto.cpp).
#include "fecho.cpp"

// Diâmetro: maior distância AO QUADRADO entre dois pontos. O(n log n).
ll diametro2(const vector<Pt<ll>>& pts) {
    vector<Pt<ll>> h = fecho(pts);
    int n = sz(h);
    if (n == 1) return 0;
    if (n == 2) return (h[0] - h[1]).norm2();
    ll best = 0;
    for (int i = 0, j = 1; i < n; i++) {
        int i2 = (i + 1) % n;
        // avança j enquanto ele se afasta da aresta i -> i2 (pontos antípodas)
        while (cross(h[i2] - h[i], h[(j + 1) % n] - h[i]) >
               cross(h[i2] - h[i], h[j] - h[i])) j = (j + 1) % n;
        best = max({best, (h[i] - h[j]).norm2(), (h[i2] - h[j]).norm2()});
    }
    return best;
}

// Largura mínima: menor distância entre duas retas paralelas que
// "apertam" o conjunto (uma delas contém uma aresta do fecho). O(n log n).
ld largura_minima(const vector<Pt<ll>>& pts) {
    vector<Pt<ll>> h = fecho(pts);
    int n = sz(h);
    if (n <= 2) return 0;
    ld best = 1e30L;
    for (int i = 0, j = 1; i < n; i++) {
        int i2 = (i + 1) % n;
        while (cross(h[i2] - h[i], h[(j + 1) % n] - h[i]) >
               cross(h[i2] - h[i], h[j] - h[i])) j = (j + 1) % n;
        ld altura = cross(h[i2] - h[i], h[j] - h[i]) / (h[i2] - h[i]).len();
        best = min(best, altura);
    }
    return best;
}
