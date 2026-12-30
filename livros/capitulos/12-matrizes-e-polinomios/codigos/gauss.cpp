// Eliminação gaussiana em reais: resolve A x = b (n equações, m
// incógnitas). Devolve 0 (sem solução), 1 (única) ou 2 (infinitas;
// x recebe uma delas, com as variáveis livres em 0). O(n m min(n, m)).
const ld EPSG = 1e-9;
int gauss(vector<vector<ld>> a, vector<ld> b, vector<ld>& x) {
    int n = sz(a), m = sz(a[0]);
    for (int i = 0; i < n; i++) a[i].push_back(b[i]);  // matriz aumentada
    vi onde(m, -1);                             // linha do pivô de cada coluna
    for (int col = 0, lin = 0; col < m && lin < n; col++) {
        int piv = lin;                          // pivoteamento parcial:
        for (int i = lin; i < n; i++)           // maior valor absoluto
            if (fabsl(a[i][col]) > fabsl(a[piv][col])) piv = i;
        if (fabsl(a[piv][col]) < EPSG) continue;
        swap(a[piv], a[lin]);
        onde[col] = lin;
        for (int i = 0; i < n; i++)             // zera a coluna nas outras
            if (i != lin) {
                ld f = a[i][col] / a[lin][col];
                for (int j = col; j <= m; j++) a[i][j] -= f * a[lin][j];
            }
        lin++;
    }
    x.assign(m, 0);
    for (int j = 0; j < m; j++)
        if (onde[j] != -1) x[j] = a[onde[j]][m] / a[onde[j]][j];
    for (int i = 0; i < n; i++) {               // confere as equações
        ld s = 0;
        for (int j = 0; j < m; j++) s += x[j] * a[i][j];
        if (fabsl(s - a[i][m]) > EPSG) return 0;
    }
    for (int j = 0; j < m; j++) if (onde[j] == -1) return 2;
    return 1;
}
