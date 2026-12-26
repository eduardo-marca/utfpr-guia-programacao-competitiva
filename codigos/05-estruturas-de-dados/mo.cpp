// Algoritmo de Mo: responde offline q consultas em intervalos [l, r]
// movendo dois ponteiros, em O((n + q) sqrt(n)) chamadas de add/rem.
// Exemplo: número de valores distintos em a[l..r]. Valores em [0, n)
// (comprima antes, se preciso).
vi mo_distintos(const vi& a, const vector<pii>& qs) {
    int n = sz(a), q = sz(qs), B = max(1, (int)(n / sqrt(max(q, 1))));
    vi ord(q), res(q), cnt(n, 0);
    iota(all(ord), 0);
    sort(all(ord), [&](int x, int y) {             // por bloco de l; r alternado
        int bx = qs[x].first / B, by = qs[y].first / B;
        if (bx != by) return bx < by;
        return bx & 1 ? qs[x].second > qs[y].second : qs[x].second < qs[y].second;
    });
    int distintos = 0, L = 0, R = -1;              // janela atual a[L..R]
    auto add = [&](int i) { if (cnt[a[i]]++ == 0) distintos++; };
    auto rem = [&](int i) { if (--cnt[a[i]] == 0) distintos--; };
    for (int id : ord) {
        auto [l, r] = qs[id];
        while (R < r) add(++R);                    // primeiro aumenta...
        while (L > l) add(--L);
        while (R > r) rem(R--);                    // ...depois diminui
        while (L < l) rem(L++);
        res[id] = distintos;
    }
    return res;
}
