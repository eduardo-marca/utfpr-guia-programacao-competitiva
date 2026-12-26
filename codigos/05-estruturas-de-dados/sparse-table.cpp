// Sparse table: consultas de mínimo em intervalo [l, r] de um vetor
// ESTÁTICO. Construção O(n log n); consulta O(1). Índices a partir de 0.
// Serve para qualquer operação idempotente (min, max, mdc, and, or).
struct SparseTable {
    vector<vll> t;          // t[k][i] = min de a[i .. i + 2^k - 1]
    SparseTable(const vll& a) : t(1, a) {
        int n = sz(a);
        for (int k = 1; (1 << k) <= n; k++) {
            t.emplace_back(n - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= n; i++)
                t[k][i] = min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        }
    }
    ll query(int l, int r) {    // min de a[l..r], com l <= r
        int k = __lg(r - l + 1);    // dois blocos de 2^k que cobrem [l, r]
        return min(t[k][l], t[k][r - (1 << k) + 1]);
    }
};
