// Soma de Minkowski de dois polígonos CONVEXOS: {a + b : a em P, b em Q}.
// Os dois em ordem anti-horária, sem vértices colineares, como sai do
// fecho convexo; servem também pontos e segmentos. O(|P| + |Q|).
// O resultado sai no mesmo formato. Requer ponto.cpp e poligono.cpp.
#include "poligono.cpp"

template<class T>
vector<Pt<T>> minkowski(vector<Pt<T>> p, vector<Pt<T>> q) {
    auto normaliza = [](vector<Pt<T>>& a) {      // começa no mais baixo
        rotate(a.begin(), min_element(all(a), [](Pt<T> s, Pt<T> t) {
            return tie(s.y, s.x) < tie(t.y, t.x); }), a.end());
    };
    normaliza(p), normaliza(q);
    int n = sz(p), m = sz(q), i = 0, j = 0;
    vector<Pt<T>> r;
    while (i < n || j < m) {
        r.push_back(p[i % n] + q[j % m]);
        Pt<T> a = p[(i + 1) % n] - p[i % n], b = q[(j + 1) % m] - q[j % m];
        int c = i == n ? -1 : j == m ? 1 : sgn(cross(a, b));
        if (c >= 0) i++;                         // aresta de P vem antes
        if (c <= 0) j++;                         // paralelas: as duas
    }
    return r;
}

// -P, para a DIFERENÇA P - Q = P + (-Q). P e Q se tocam se e só se a
// origem está em P - Q; a distância entre eles é a da origem a P - Q.
template<class T> vector<Pt<T>> oposto(vector<Pt<T>> p) {
    for (auto& a : p) a = Pt<T>(-a.x, -a.y);
    return p;
}

// Distância entre dois convexos (0 se eles se tocam ou se cruzam).
ld distancia_convexos(const vector<Pt<ll>>& p, const vector<Pt<ll>>& q) {
    vector<Pt<ll>> d = minkowski(p, oposto(q));
    int n = sz(d);
    if (n >= 3 && em_convexo(d, Pt<ll>(0, 0)) >= 0) return 0;
    ld melhor = d[0].len();
    for (int i = 0; i < n; i++) {          // da origem a cada aresta
        Pt<ll> a = d[i], b = d[(i + 1) % n], v = b - a;
        melhor = min(melhor, a.len());
        if (dot(a, v) < 0 && dot(b, v) > 0)
            melhor = min(melhor, llabs(cross(a, b)) / v.len());
    }
    return melhor;
}
