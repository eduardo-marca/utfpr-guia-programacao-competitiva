// Final 2025 L (Lonely Creatures): duas retas se cruzam dentro da parábola
// quando as suas cordas têm pontas intercaladas. Ordenação exata das raízes
// e Fenwick. O(N log N).
// Cole aqui a Fenwick do capítulo de estruturas de dados
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll a, b;
    cin >> n >> a >> b;
    struct Ponta { ll m, d; int s, id; };          // m + s * sqrt(d)
    vector<Ponta> p;
    for (int i = 0; i < n; i++) {
        ll m, c;
        cin >> m >> c;
        ll d = m * m - 4 * a * (b - c);
        if (d <= 0) continue;                      // não entra na parábola
        p.push_back({m, d, -1, i}), p.push_back({m, d, 1, i});
    }
    auto sinal = [](ll x) { return (x > 0) - (x < 0); };
    // sinal de k + s sqrt(d), só com inteiros
    auto sinal1 = [&](ll k, int s, ll d) {
        if (sinal(k) * s >= 0) return k ? sinal(k) : (d ? s : 0);
        return sinal(k) * sinal(k * k - d);
    };
    // sinal de (x.m + x.s sqrt(x.d)) - (y.m + y.s sqrt(y.d))
    auto compara = [&](const Ponta& x, const Ponta& y) {
        ll k = x.m - y.m;
        int e = sinal1(k, x.s, x.d);               // k + x.s sqrt(x.d)
        if (e != y.s) return e ? e : -y.s;
        // mesmo sinal: compara os quadrados, k^2 + x.d - y.d + 2 k x.s sqrt
        ll w = 4 * k * k * x.d;
        return e * sinal1(k * k + x.d - y.d, k ? sinal(k) * x.s : 1, w);
    };
    sort(all(p), [&](const Ponta& x, const Ponta& y) {
        return compara(x, y) < 0;
    });
    vi e(n, -1), d(n, -1);                         // posições das duas pontas
    int r = 0;
    for (int i = 0; i < sz(p); i++) {
        if (i && compara(p[i - 1], p[i])) r++;
        (p[i].s < 0 ? e : d)[p[i].id] = r;
    }
    vector<vi> abre(r + 1);
    for (int i = 0; i < n; i++)
        if (e[i] != -1) abre[e[i]].push_back(d[i]);
    // pares com e1 < e2 < d1 < d2
    Fenwick f(r + 1);
    ll res = 0;
    for (int x = 0; x <= r; x++) {
        for (int y : abre[x]) res += f.soma(x + 1, y - 1);
        for (int y : abre[x]) f.add(y, 1);
    }
    cout << res << '\n';
}
