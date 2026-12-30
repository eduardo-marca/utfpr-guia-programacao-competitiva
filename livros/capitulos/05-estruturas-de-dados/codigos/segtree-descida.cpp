// Descida na segment tree (máximo): primeiro(l, x) devolve o menor
// i >= l com a[i] >= x, ou -1 se não existe. Atribuição pontual.
// Tudo O(log n). Índices a partir de 0.
struct SegMax {
    int n;
    vll t;
    SegMax(const vll& a) : n(sz(a)), t(4 * max(1, sz(a)), LLONG_MIN) {
        build(a, 1, 0, n - 1);
    }
    void build(const vll& a, int no, int l, int r) {
        if (l == r) { t[no] = a[l]; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        t[no] = max(t[2 * no], t[2 * no + 1]);
    }
    void update(int i, ll v, int no, int l, int r) {
        if (l == r) { t[no] = v; return; }
        int m = (l + r) / 2;
        if (i <= m) update(i, v, 2 * no, l, m);
        else update(i, v, 2 * no + 1, m + 1, r);
        t[no] = max(t[2 * no], t[2 * no + 1]);
    }
    int primeiro(int ql, ll x, int no, int l, int r) {
        if (r < ql || t[no] < x) return -1;     // fora ou ninguém aqui serve
        if (l == r) return l;
        int m = (l + r) / 2;
        int res = primeiro(ql, x, 2 * no, l, m);    // tenta a esquerda antes
        return res != -1 ? res : primeiro(ql, x, 2 * no + 1, m + 1, r);
    }
    void update(int i, ll v) { update(i, v, 1, 0, n - 1); }
    int primeiro(int l, ll x) { return primeiro(l, x, 1, 0, n - 1); }
};
