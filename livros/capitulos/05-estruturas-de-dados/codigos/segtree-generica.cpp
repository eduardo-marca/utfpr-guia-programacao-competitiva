// Segment tree genérica com lazy, para adaptar a cada problema (ideia da
// lazy_segtree da AtCoder Library, CC0). Índices a partir de 0, intervalos
// fechados [l, r]; O(log n) chamadas de junta/aplica/compoe. Defina antes:
//   struct No (No() é o neutro) e struct Marca (Marca() é a identidade);
//   No junta(const No& a, const No& b)      associativa; a antes de b
//   void aplica(No& x, const Marca& m, int len)    m nos len elementos
//   Marca compoe(const Marca& nova, const Marca& velha)  velha, depois nova
template <class No, class Marca>
struct SegGen {
    int n;
    vector<No> t;
    vector<Marca> lz;
    vector<char> pend;                // pend[no]: lz[no] falta nos filhos
    SegGen(const vector<No>& a)
        : n(sz(a)), t(4 * max(1, n)), lz(4 * max(1, n)), pend(4 * max(1, n)) {
        build(a, 1, 0, n - 1);
    }
    void build(const vector<No>& a, int no, int l, int r) {
        if (l == r) { t[no] = a[l]; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    void poe(int no, int len, const Marca& mk) {   // mk no nó inteiro
        aplica(t[no], mk, len);
        lz[no] = pend[no] ? compoe(mk, lz[no]) : mk;
        pend[no] = 1;
    }
    void desce(int no, int l, int r) {
        if (!pend[no]) return;
        int m = (l + r) / 2;
        poe(2 * no, m - l + 1, lz[no]), poe(2 * no + 1, r - m, lz[no]);
        lz[no] = Marca(), pend[no] = 0;
    }
    void atualiza(int ql, int qr, const Marca& mk, int no, int l, int r) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { poe(no, r - l + 1, mk); return; }
        desce(no, l, r);
        int m = (l + r) / 2;
        atualiza(ql, qr, mk, 2 * no, l, m);
        atualiza(ql, qr, mk, 2 * no + 1, m + 1, r);
        t[no] = junta(t[2 * no], t[2 * no + 1]);
    }
    No consulta(int ql, int qr, int no, int l, int r) {
        if (qr < l || r < ql) return No();
        if (ql <= l && r <= qr) return t[no];
        desce(no, l, r);
        int m = (l + r) / 2;
        return junta(consulta(ql, qr, 2 * no, l, m),
                     consulta(ql, qr, 2 * no + 1, m + 1, r));
    }
    // mk em a[l..r] (a[i] = v: uma marca de atribuição em [i, i]);
    // consulta devolve a junção de a[l..r]
    void atualiza(int l, int r, const Marca& mk) {
        atualiza(l, r, mk, 1, 0, n - 1);
    }
    No consulta(int l, int r) { return consulta(l, r, 1, 0, n - 1); }
};
