// Segment tree com propagação preguiçosa (lazy). Índices a partir de 0.
// Atualizações em intervalo: somar(l, r, v) e atribuir(l, r, v).
// Consultas em intervalo: soma(l, r) e minimo(l, r). Tudo O(log n).
// A marca pendente de um nó é "atribua x (se tem_atr) e depois some ad".
struct SegLazy {
    struct No { ll soma = 0, mn = 0; };
    struct Marca { bool tem_atr = false; ll atr = 0, ad = 0; };
    int n;
    vector<No> t;
    vector<Marca> lz;
    SegLazy(const vll& a) : n(sz(a)) {
        t.resize(4 * max(1, n)), lz.resize(4 * max(1, n));
        build(a, 1, 0, n - 1);
    }
    static No junta(No x, No y) { return {x.soma + y.soma, min(x.mn, y.mn)}; }
    void build(const vll& a, int no, int l, int r) {
        if (l == r) { t[no] = {a[l], a[l]}; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    // aplica a marca mk ao nó inteiro [l, r] e a compõe com a já existente
    void aplica(int no, int l, int r, Marca mk) {
        ll len = r - l + 1;
        if (mk.tem_atr) {
            t[no] = {mk.atr * len, mk.atr};
            lz[no] = {true, mk.atr, 0};           // atribuição apaga as somas
        }
        t[no].soma += mk.ad * len, t[no].mn += mk.ad;
        lz[no].ad += mk.ad;
    }
    void desce(int no, int l, int r) {            // empurra a marca aos filhos
        if (!lz[no].tem_atr && lz[no].ad == 0) return;
        int m = (l + r) / 2;
        aplica(2 * no, l, m, lz[no]), aplica(2 * no + 1, m + 1, r, lz[no]);
        lz[no] = Marca();
    }
    void update(int ql, int qr, Marca mk, int no, int l, int r) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { aplica(no, l, r, mk); return; }
        desce(no, l, r);
        int m = (l + r) / 2;
        update(ql, qr, mk, 2 * no, l, m);
        update(ql, qr, mk, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    No query(int ql, int qr, int no, int l, int r) {
        if (qr < l || r < ql) return {0, LLONG_MAX};   // neutro
        if (ql <= l && r <= qr) return t[no];
        desce(no, l, r);
        int m = (l + r) / 2;
        return junta(query(ql, qr, 2 * no, l, m),
                     query(ql, qr, 2 * no + 1, m + 1, r));
    }
    void somar(int l, int r, ll v) { update(l, r, {false, 0, v}, 1, 0, n - 1); }
    void atribuir(int l, int r, ll v) { update(l, r, {true, v, 0}, 1, 0, n - 1); }
    ll soma(int l, int r) { return query(l, r, 1, 0, n - 1).soma; }
    ll minimo(int l, int r) { return query(l, r, 1, 0, n - 1).mn; }
};
