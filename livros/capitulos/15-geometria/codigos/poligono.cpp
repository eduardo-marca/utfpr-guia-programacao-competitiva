// Polígonos, dados pelos vértices em ordem (horária ou anti-horária).
// Requer o Código do ponto (ponto.cpp).
#include "ponto.cpp"

// Fórmula do laço: DOBRO da área com sinal (> 0 se anti-horário). O(n).
template<class T> T area2(const vector<Pt<T>>& p) {
    T a = 0;
    for (int i = 0, n = sz(p); i < n; i++) a += cross(p[i], p[(i + 1) % n]);
    return a;
}

// Vértices inteiros: pontos inteiros na borda (B) e no interior (I),
// pelo teorema de Pick: A = I + B/2 - 1.
ll pontos_borda(const vector<Pt<ll>>& p) {
    ll b = 0;
    for (int i = 0, n = sz(p); i < n; i++) {
        Pt<ll> d = p[(i + 1) % n] - p[i];
        b += gcd(llabs(d.x), llabs(d.y));
    }
    return b;
}
ll pontos_interiores(const vector<Pt<ll>>& p) {
    return (llabs(area2(p)) - pontos_borda(p) + 2) / 2;
}

// Ponto em polígono simples qualquer: 1 dentro, 0 na borda, -1 fora.
// Conta quantas arestas a semirreta horizontal à direita de q cruza. O(n).
template<class T> int em_poligono(const vector<Pt<T>>& p, Pt<T> q) {
    bool dentro = false;
    for (int i = 0, n = sz(p); i < n; i++) {
        Pt<T> a = p[i], b = p[(i + 1) % n];
        if (ccw(a, b, q) == 0 && sgn(dot(a - q, b - q)) <= 0) return 0;
        if (b.y < a.y) swap(a, b);                  // a embaixo, b em cima
        if (a.y <= q.y && q.y < b.y && ccw(a, b, q) > 0) dentro = !dentro;
    }
    return dentro ? 1 : -1;
}

// Ponto em polígono CONVEXO, anti-horário, sem três vértices colineares,
// n >= 3: 1 dentro, 0 na borda, -1 fora. Busca binária no "leque" de
// triângulos p[0], p[i], p[i+1]. O(log n).
template<class T> int em_convexo(const vector<Pt<T>>& p, Pt<T> q) {
    int n = sz(p);
    if (ccw(p[0], p[1], q) < 0 || ccw(p[0], p[n - 1], q) > 0) return -1;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (ccw(p[0], p[m], q) >= 0) l = m;
        else r = m;
    }
    int c = ccw(p[l], p[l + 1], q);                 // q no triângulo 0, l, l+1?
    if (c < 0) return -1;
    if (c == 0) return 0;
    if (l == 1 && ccw(p[0], p[1], q) == 0) return 0;
    if (l + 1 == n - 1 && ccw(p[0], p[n - 1], q) == 0) return 0;
    return 1;
}

// Centroide (centro de massa) de um polígono de área não nula.
Pt<ld> centroide(const vector<Pt<ld>>& p) {
    Pt<ld> c;
    ld a = 0;
    for (int i = 0, n = sz(p); i < n; i++) {
        ld w = cross(p[i], p[(i + 1) % n]);
        c = c + (p[i] + p[(i + 1) % n]) * w, a += w;
    }
    return c / (3 * a);
}
