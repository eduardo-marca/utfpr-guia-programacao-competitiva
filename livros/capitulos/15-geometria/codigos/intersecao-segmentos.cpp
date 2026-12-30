// Existe algum par de segmentos que se intersectam? Varredura de
// Shamos-Hoey: os segmentos ativos ficam ordenados por y na reta de
// varredura, e só vizinhos nessa ordem precisam ser testados.
// Devolve um par {i, j} que se intersecta, ou {-1, -1}. O(n log n).
// Coordenadas inteiras (|x|, |y| <= 1e9). Requer segmentos.cpp.
#include "segmentos.cpp"

pii algum_cruzamento(vector<pair<Pt<ll>, Pt<ll>>> s) {
    int n = sz(s);
    for (auto& [a, b] : s) if (b < a) swap(a, b);      // a à esquerda
    // y do segmento em x0, como fração num / den (den > 0)
    auto y_em = [&](int i, ll x0) -> pair<__int128, __int128> {
        auto [a, b] = s[i];
        if (a.x == b.x) return {a.y, 1};               // vertical: y de baixo
        return {(__int128)a.y * (b.x - a.x) + (__int128)(b.y - a.y) * (x0 - a.x),
                b.x - a.x};
    };
    auto menor = [&](int i, int j) {           // i abaixo de j na varredura?
        ll x0 = max(s[i].first.x, s[j].first.x);
        auto [ni, di] = y_em(i, x0);
        auto [nj, dj] = y_em(j, x0);
        if (ni * dj != nj * di) return ni * dj < nj * di;
        return i < j;                           // empate: só se intersectam
    };
    set<int, decltype(menor)> ativos(menor);
    vector<tuple<ll, int, int>> ev;             // {x, 0 entra / 1 sai, i}
    for (int i = 0; i < n; i++)
        ev.push_back({s[i].first.x, 0, i}),
        ev.push_back({s[i].second.x, 1, i});
    sort(all(ev));
    auto testa = [&](int i, int j) {
        return intersectam(s[i].first, s[i].second, s[j].first, s[j].second);
    };
    for (auto [x, tipo, i] : ev) {
        if (tipo == 0) {
            auto it = ativos.lower_bound(i);
            if (it != ativos.end() && testa(i, *it)) return {i, *it};
            if (it != ativos.begin() && testa(i, *prev(it)))
                return {i, *prev(it)};
            ativos.insert(it, i);
        } else {
            auto it = ativos.find(i);
            auto nx = next(it);
            if (it != ativos.begin() && nx != ativos.end() &&
                testa(*prev(it), *nx))
                return {*prev(it), *nx};
            ativos.erase(it);
        }
    }
    return {-1, -1};
}
