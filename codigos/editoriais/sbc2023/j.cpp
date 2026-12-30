#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2023 J (Jogo de Vôlei): ponto de um retângulo mais distante de N
// pontos. Candidatos: cantos, quebras de cada borda (envoltória de
// parábolas) e vértices de Voronoi (triangulação de Delaunay). O(N log N).

// Triangulação de Delaunay por divisão e conquista (Guibas e Stolfi, 1985),
// com pontos inteiros distintos e ordenados por (x, y). As arestas são
// dirigidas: e vai de org[e] a org[e ^ 1]. Em volta de cada ponto elas
// formam um anel: prox[e] é a seguinte no sentido anti-horário; ant[e], no
// horário. Aresta apagada tem org = -1. Coordenadas de até 10^5 em módulo.
struct Delaunay {
    vector<pll> p;
    vi org, prox, ant;
    Delaunay(const vector<pll>& pontos) : p(pontos) {
        if (sz(p) > 1) resolve(0, sz(p) - 1);
    }
    int dest(int e) { return org[e ^ 1]; }
    int seguinte(int e) { return ant[e ^ 1]; }  // na face à esquerda de e
    ll vira(int a, int b, int c) {              // > 0: c à esquerda de a->b
        return (p[b].first - p[a].first) * (p[c].second - p[a].second)
             - (p[b].second - p[a].second) * (p[c].first - p[a].first);
    }
    // d está dentro do círculo de a, b, c (em sentido anti-horário)?
    bool dentro(int a, int b, int c, int d) {
        auto norma = [&](int i) {
            ll x = p[i].first - p[d].first, y = p[i].second - p[d].second;
            return (__int128)(x * x + y * y);
        };
        return norma(a) * vira(d, b, c) + norma(b) * vira(d, c, a)
             + norma(c) * vira(d, a, b) > 0;
    }
    int nova(int a, int b) {
        int e = sz(org);
        for (int v : {a, b}) {
            org.push_back(v);
            prox.push_back(sz(prox)), ant.push_back(sz(ant));
        }
        return e;
    }
    void insere(int e, int f) {                 // e logo depois de f no anel
        prox[e] = prox[f], ant[prox[f]] = e;
        prox[f] = e, ant[e] = f;
    }
    void apaga(int e) {
        for (int f : {e, e ^ 1}) {
            prox[ant[f]] = prox[f], ant[prox[f]] = ant[f];
            org[f] = -1;
        }
    }
    // aresta do fim de a ao começo de b, fechando a face à esquerda delas
    int liga(int a, int b) {
        int e = nova(dest(a), org[b]);
        insere(e, seguinte(a));
        insere(e ^ 1, b);
        return e;
    }
    // Triangula p[l..r]. Devolve duas arestas do fecho: a que sai do ponto
    // mais à esquerda (anti-horária) e a do mais à direita (horária).
    pii resolve(int l, int r) {
        if (r - l == 1) {
            int a = nova(l, r);
            return {a, a ^ 1};
        }
        if (r - l == 2) {
            int a = nova(l, l + 1), b = nova(l + 1, r);
            insere(b, a ^ 1);
            ll s = vira(l, l + 1, r);
            if (s == 0) return {a, b ^ 1};
            int c = liga(b, a);
            return s > 0 ? pii(a, b ^ 1) : pii(c ^ 1, c);
        }
        int meio = (l + r) / 2;
        auto [le, li] = resolve(l, meio);
        auto [ri, re] = resolve(meio + 1, r);
        while (true) {                          // tangente inferior
            if (vira(org[li], dest(li), org[ri]) > 0) li = seguinte(li);
            else if (vira(org[ri], dest(ri), org[li]) < 0) ri = prox[ri ^ 1];
            else break;
        }
        int base = liga(ri ^ 1, li);            // da direita para a esquerda
        if (org[li] == org[le]) le = base ^ 1;
        if (org[ri] == org[re]) re = base;
        auto acima = [&](int e) {
            return vira(org[base], dest(base), dest(e)) < 0;
        };
        while (true) {                          // costura de baixo para cima
            int a = prox[base ^ 1], b = ant[base];
            if (acima(a))
                while (dentro(dest(base), org[base], dest(a), dest(prox[a]))) {
                    int t = prox[a];
                    apaga(a);
                    a = t;
                }
            if (acima(b))
                while (dentro(dest(base), org[base], dest(b), dest(ant[b]))) {
                    int t = ant[b];
                    apaga(b);
                    b = t;
                }
            bool va = acima(a), vb = acima(b);
            if (!va && !vb) break;
            if (!va || (vb && dentro(dest(a), org[a], org[b], dest(b))))
                base = liga(b, base ^ 1);
            else
                base = liga(base ^ 1, a ^ 1);
        }
        return {le, re};
    }
};

// Maior distância de um ponto do segmento y = h, x em [x1, x2], ao ponto
// mais próximo de p (ordenado por x), só nas quebras internas ao segmento.
ld borda(const vector<pll>& p, ll h, ll x1, ll x2) {
    vector<pll> f;                      // parábolas (x - a)^2 + b: {a, b}
    auto corta = [&](pll u, pll v) {    // onde v passa a ser menor que u
        return (ld)(v.first * v.first + v.second
                    - u.first * u.first - u.second)
             / (ld)(2 * (v.first - u.first));
    };
    for (auto [x, y] : p) {
        pll v = {x, (y - h) * (y - h)};
        if (sz(f) && f.back().first == x) {
            if (f.back().second <= v.second) continue;
            f.pop_back();
        }
        while (sz(f) > 1 && corta(f[sz(f) - 2], f.back()) >= corta(f.back(), v))
            f.pop_back();
        f.push_back(v);
    }
    ld res = 0;
    for (int i = 0; i + 1 < sz(f); i++) {
        ld x = corta(f[i], f[i + 1]), d = x - (ld)f[i].first;
        if (x1 <= x && x <= x2) res = max(res, sqrtl(d * d + (ld)f[i].second));
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll x1 = 1e9, y1 = 1e9, x2 = -1e9, y2 = -1e9;
    for (int i = 0; i < 4; i++) {
        ll x, y;
        cin >> x >> y;
        x1 = min(x1, x), x2 = max(x2, x);
        y1 = min(y1, y), y2 = max(y2, y);
    }
    int n;
    cin >> n;
    vector<pll> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(all(p));
    p.erase(unique(all(p)), p.end());
    ld res = 0;
    for (ll x : {x1, x2})
        for (ll y : {y1, y2}) {
            ll d = LLONG_MAX;
            for (auto [a, b] : p)
                d = min(d, (a - x) * (a - x) + (b - y) * (b - y));
            res = max(res, sqrtl((ld)d));
        }
    for (ll y : {y1, y2}) res = max(res, borda(p, y, x1, x2));
    vector<pll> q;                      // o mesmo com x e y trocados
    for (auto [x, y] : p) q.push_back({y, x});
    sort(all(q));
    for (ll x : {x1, x2}) res = max(res, borda(q, x, y1, y2));

    Delaunay t(p);
    for (int e = 0; e < sz(t.org); e++) {
        if (t.org[e] < 0) continue;
        int a = t.org[e], b = t.dest(e), c = t.dest(t.seguinte(e));
        ll det = 2 * t.vira(a, b, c);
        if (det <= 0) continue;         // face de fora
        // centro do círculo, relativo ao ponto a
        ll bx = p[b].first - p[a].first, by = p[b].second - p[a].second;
        ll cx = p[c].first - p[a].first, cy = p[c].second - p[a].second;
        ll nb = bx * bx + by * by, nc = cx * cx + cy * cy;
        ld x = (ld)(nb * cy - nc * by) / (ld)det;
        ld y = (ld)(nc * bx - nb * cx) / (ld)det;
        ld px = x + (ld)p[a].first, py = y + (ld)p[a].second;
        if (x1 <= px && px <= x2 && y1 <= py && py <= y2)
            res = max(res, sqrtl(x * x + y * y));
    }
    cout << fixed << setprecision(9) << res << '\n';
}
