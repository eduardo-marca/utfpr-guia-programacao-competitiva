// Segment tree beats: chmin(l, r, x) faz a[i] = min(a[i], x) em a[l..r];
// soma(l, r) e maximo(l, r). Índices a partir de 0. O(log n) amortizado
// por operação: O((n + q) log n) no total.
// Cada nó guarda o máximo, o segundo máximo (estrito), quantas vezes o
// máximo aparece e a soma.
struct SegBeats {
    struct No { ll mx1, mx2, cnt, soma; };
    int n;
    vector<No> t;
    SegBeats(const vll& a) : n(sz(a)), t(4 * max(1, sz(a))) {
        build(a, 1, 0, n - 1);
    }
    static No junta(const No& a, const No& b) {
        ll s = a.soma + b.soma;
        if (a.mx1 == b.mx1) return {a.mx1, max(a.mx2, b.mx2), a.cnt + b.cnt, s};
        if (a.mx1 > b.mx1) return {a.mx1, max(a.mx2, b.mx1), a.cnt, s};
        return {b.mx1, max(a.mx1, b.mx2), b.cnt, s};
    }
    void build(const vll& a, int no, int l, int r) {
        if (l == r) { t[no] = {a[l], LLONG_MIN, 1, a[l]}; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    void aplica(int no, ll x) {           // baixa o máximo para x (mx2 < x)
        if (x >= t[no].mx1) return;
        t[no].soma -= (t[no].mx1 - x) * t[no].cnt;
        t[no].mx1 = x;
    }
    void desce(int no) {                  // filhos herdam o novo máximo
        aplica(2 * no, t[no].mx1), aplica(2 * no + 1, t[no].mx1);
    }
    void chmin(int ql, int qr, ll x, int no, int l, int r) {
        if (qr < l || r < ql || t[no].mx1 <= x) return;  // nada muda
        if (ql <= l && r <= qr && t[no].mx2 < x) { aplica(no, x); return; }
        desce(no);                        // x <= mx2: desce até separar
        int m = (l + r) / 2;
        chmin(ql, qr, x, 2 * no, l, m), chmin(ql, qr, x, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    No query(int ql, int qr, int no, int l, int r) {
        if (qr < l || r < ql) return {LLONG_MIN, LLONG_MIN, 0, 0};
        if (ql <= l && r <= qr) return t[no];
        desce(no);
        int m = (l + r) / 2;
        return junta(query(ql, qr, 2 * no, l, m),
                     query(ql, qr, 2 * no + 1, m + 1, r));
    }
    void chmin(int l, int r, ll x) { chmin(l, r, x, 1, 0, n - 1); }
    ll soma(int l, int r) { return query(l, r, 1, 0, n - 1).soma; }
    ll maximo(int l, int r) { return query(l, r, 1, 0, n - 1).mx1; }
};
