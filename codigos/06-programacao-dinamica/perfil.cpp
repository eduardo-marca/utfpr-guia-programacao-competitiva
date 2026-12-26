// DP sobre perfis (broken profile): número de formas de cobrir uma grade
// n x m com dominós 1x2, módulo mod (CSES Counting Tilings). As células
// são processadas coluna a coluna, de cima para baixo. Antes da célula
// (i, j), o bit r da máscara diz se a célula da "fronteira" na linha r
// já está ocupada: para r < i é a célula (r, j+1); para r >= i, (r, j).
// O(n m 2^n) tempo, O(2^n) memória. n é a dimensão menor (n <= ~12).
ll ladrilhos(int n, int m, ll mod) {
    vll dp(1 << n, 0), nd(1 << n);
    dp[0] = 1;
    for (int j = 0; j < m; j++)
        for (int i = 0; i < n; i++) {
            fill(all(nd), 0);
            for (int S = 0; S < (1 << n); S++) {
                if (!dp[S]) continue;
                ll v = dp[S];
                if (S >> i & 1) {                   // já coberta: (i, j+1) livre
                    nd[S ^ 1 << i] = (nd[S ^ 1 << i] + v) % mod;
                    continue;
                }
                // horizontal: cobre (i, j) e (i, j+1)
                nd[S | 1 << i] = (nd[S | 1 << i] + v) % mod;
                // vertical: cobre (i, j) e (i+1, j)
                if (i + 1 < n && !(S >> (i + 1) & 1))
                    nd[S | 1 << (i + 1)] = (nd[S | 1 << (i + 1)] + v) % mod;
            }
            swap(dp, nd);
        }
    return dp[0];
}
