// Segment tree recursiva: soma em intervalo e atribuição pontual.
// Índices a partir de 0; build O(n); query e update O(log n).
// Para outra operação, troque "+" em junta() e o neutro (0) em query().
struct SegTree {
    int n;
    vll t;                                    // t[no]: soma do seu intervalo
    SegTree(const vll& a) : n(sz(a)), t(4 * max(1, sz(a))) {
        build(a, 1, 0, n - 1);
    }
    static ll junta(ll x, ll y) { return x + y; }
    void build(const vll& a, int no, int l, int r) {
        if (l == r) { t[no] = a[l]; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    ll query(int ql, int qr, int no, int l, int r) {
        if (qr < l || r < ql) return 0;        // disjunto: neutro
        if (ql <= l && r <= qr) return t[no];  // contido: usa o nó inteiro
        int m = (l + r) / 2;
        return junta(query(ql, qr, 2 * no, l, m),
                     query(ql, qr, 2 * no + 1, m + 1, r));
    }
    void update(int i, ll v, int no, int l, int r) {
        if (l == r) { t[no] = v; return; }
        int m = (l + r) / 2;
        if (i <= m) update(i, v, 2 * no, l, m);
        else update(i, v, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    ll query(int l, int r) { return query(l, r, 1, 0, n - 1); }  // a[l..r]
    void update(int i, ll v) { update(i, v, 1, 0, n - 1); }      // a[i] = v
};
