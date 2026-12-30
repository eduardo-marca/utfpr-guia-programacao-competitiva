// Final 2022 G (Gravitational Wave Detector): três estações alinhadas,
// uma no meio das outras: a no 1º polígono, b no 2º e c dado. Três somas
// de Minkowski e ponto em polígono convexo. O((m1 + m2) + n log m).
// Cole aqui o ponto, o ponto em polígono convexo e a soma de Minkowski
// da apostila (ponto.cpp, poligono.cpp, minkowski.cpp):
#include "capitulos/15-geometria/codigos/minkowski.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    auto le = []() {
        int m;
        cin >> m;
        vector<Pt<ll>> p(m);
        for (auto& v : p) cin >> v.x >> v.y;
        return p;
    };
    auto dobro = [](vector<Pt<ll>> p) {
        for (auto& v : p) v = v * 2;
        return p;
    };
    vector<Pt<ll>> p = le(), q = le();
    auto meio_c = minkowski(p, q);                  // 2c = a + b
    auto meio_a = minkowski(dobro(p), oposto(q));   // c = 2a - b
    auto meio_b = minkowski(dobro(q), oposto(p));   // c = 2b - a
    for (Pt<ll> c : le())
        cout << (em_convexo(meio_c, c * 2) >= 0 || em_convexo(meio_a, c) >= 0
                 || em_convexo(meio_b, c) >= 0 ? 'Y' : 'N');
    cout << '\n';
}
