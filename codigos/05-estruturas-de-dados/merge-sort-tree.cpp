// Merge sort tree: cada nó guarda, ordenados, os valores do seu intervalo.
// conta(l, r, x): quantos a[i] <= x com l <= i <= r, em O(log^2 n).
// Construção O(n log n) em tempo e memória. Índices a partir de 0.
// Vetor estático (sem atualizações).
struct MergeSortTree {
    int n;
    vector<vll> t;
    MergeSortTree(const vll& a) : n(sz(a)), t(4 * max(1, sz(a))) {
        build(a, 1, 0, n - 1);
    }
    void build(const vll& a, int no, int l, int r) {
        if (l == r) { t[no] = {a[l]}; return; }
        int m = (l + r) / 2;
        build(a, 2 * no, l, m), build(a, 2 * no + 1, m + 1, r);
        merge(all(t[2 * no]), all(t[2 * no + 1]), back_inserter(t[no]));
    }
    int conta(int ql, int qr, ll x, int no, int l, int r) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr)               // busca binária no nó
            return upper_bound(all(t[no]), x) - t[no].begin();
        int m = (l + r) / 2;
        return conta(ql, qr, x, 2 * no, l, m) +
               conta(ql, qr, x, 2 * no + 1, m + 1, r);
    }
    int conta(int l, int r, ll x) { return conta(l, r, x, 1, 0, n - 1); }
};
