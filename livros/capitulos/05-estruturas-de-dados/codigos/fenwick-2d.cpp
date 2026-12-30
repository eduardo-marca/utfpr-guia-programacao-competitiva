// Fenwick 2D: soma em retângulo com atualização pontual numa grade n x m.
// Índices a partir de 0; operações em O(log n * log m).
struct Fenwick2D {
    int n, m;
    vector<vll> t;
    Fenwick2D(int n, int m) : n(n), m(m), t(n + 1, vll(m + 1, 0)) {}
    void add(int x, int y, ll v) {      // g[x][y] += v
        for (int i = x + 1; i <= n; i += i & -i)
            for (int j = y + 1; j <= m; j += j & -j) t[i][j] += v;
    }
    ll soma(int x, int y) {             // retângulo [0, x) x [0, y)
        ll s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += t[i][j];
        return s;
    }
    ll soma(int x1, int y1, int x2, int y2) {   // [x1..x2] x [y1..y2]
        return soma(x2 + 1, y2 + 1) - soma(x1, y2 + 1) - soma(x2 + 1, y1)
               + soma(x1, y1);
    }
};
