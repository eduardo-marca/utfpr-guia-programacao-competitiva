// Segment tree dinâmica (esparsa): os nós são criados sob demanda.
// Posições em [lo, hi] (ex.: 0..1e9 ou negativas), todas começando em 0.
// add(i, v): a[i] += v; query(l, r): soma de a[l..r]. O(log(hi - lo))
// cada; memória O(q log(hi - lo)) nós (use t.reserve se souber q).
struct SegDin {
    struct No { ll s = 0; int e = 0, d = 0; };    // e, d: filhos (0 = nulo)
    vector<No> t;
    ll lo, hi;
    SegDin(ll lo, ll hi) : t(2), lo(lo), hi(hi) {} // t[0] nulo, t[1] raiz
    int novo() { t.emplace_back(); return sz(t) - 1; }
    void add(int no, ll l, ll r, ll i, ll v) {
        t[no].s += v;
        if (l == r) return;
        ll m = l + (r - l) / 2;
        if (i <= m) {
            if (!t[no].e) { int k = novo(); t[no].e = k; }
            add(t[no].e, l, m, i, v);
        } else {
            if (!t[no].d) { int k = novo(); t[no].d = k; }
            add(t[no].d, m + 1, r, i, v);
        }
    }
    ll query(int no, ll l, ll r, ll ql, ll qr) {
        if (!no || qr < l || r < ql) return 0;    // nó inexistente: tudo 0
        if (ql <= l && r <= qr) return t[no].s;
        ll m = l + (r - l) / 2;
        return query(t[no].e, l, m, ql, qr) +
               query(t[no].d, m + 1, r, ql, qr);
    }
    void add(ll i, ll v) { add(1, lo, hi, i, v); }
    ll query(ll l, ll r) { return query(1, lo, hi, l, r); }
};
