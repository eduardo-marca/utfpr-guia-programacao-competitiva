// Par de pontos mais próximo, com varredura em x e um set ordenado por y.
// Devolve {distância ao quadrado, i, j}. n >= 2. O(n log n). Requer ponto.cpp.
#include "ponto.cpp"

tuple<ll, int, int> par_proximo(const vector<Pt<ll>>& p) {
    int n = sz(p);
    vi id(n);
    iota(all(id), 0);
    sort(all(id), [&](int a, int b) { return p[a] < p[b]; });   // por x
    set<pair<ll, int>> ativos;                  // {y, índice}, faixa em x
    ll best = LLONG_MAX;
    int bi = -1, bj = -1;
    for (int k = 0, l = 0; k < n; k++) {
        int i = id[k];
        ll d = best == LLONG_MAX ? LLONG_MAX / 4 : (ll)sqrtl((ld)best) + 1;
        while (l < k && p[i].x - p[id[l]].x > d)       // sai da faixa
            ativos.erase({p[id[l]].y, id[l]}), l++;
        // candidatos com |y - p[i].y| <= d: O(1) deles (no máximo ~8)
        auto it = ativos.lower_bound({p[i].y - d, INT_MIN});
        for (; it != ativos.end() && it->first <= p[i].y + d; it++) {
            ll d2 = (p[i] - p[it->second]).norm2();
            if (d2 < best) best = d2, bi = it->second, bj = i;
        }
        ativos.insert({p[i].y, i});
    }
    return {best, bi, bj};
}
