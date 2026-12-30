// Eliminação gaussiana módulo primo P: posto, determinante, sistema e
// inversa. Entradas em [0, P). O(n^3).
struct GaussMod {
    ll P;
    GaussMod(ll P) : P(P) {}
    ll pot(ll a, ll e) {
        ll r = 1;
        for (a %= P; e > 0; e >>= 1, a = a * a % P)
            if (e & 1) r = r * a % P;
        return r;
    }
    // escalona a (forma escalonada reduzida) usando só as primeiras
    // 'cols' colunas como pivôs; devolve {posto, determinante} (o
    // determinante só faz sentido se a for quadrada e cols = n)
    pair<int, ll> escalona(vector<vll>& a, int cols) {
        int n = sz(a), lin = 0;
        ll det = 1;
        for (int col = 0; col < cols && lin < n; col++) {
            int piv = -1;
            for (int i = lin; i < n; i++) if (a[i][col]) { piv = i; break; }
            if (piv == -1) { det = 0; continue; }
            if (piv != lin) swap(a[piv], a[lin]), det = (P - det) % P;
            det = det * a[lin][col] % P;
            ll inv = pot(a[lin][col], P - 2);
            for (ll& v : a[lin]) v = v * inv % P;     // pivô vira 1
            for (int i = 0; i < n; i++)
                if (i != lin && a[i][col]) {
                    ll f = a[i][col];
                    for (int j = col; j < sz(a[i]); j++)
                        a[i][j] = ((a[i][j] - f * a[lin][j]) % P + P) % P;
                }
            lin++;
        }
        if (lin < cols) det = 0;
        return {lin, det};
    }
    int posto(vector<vll> a) { return escalona(a, sz(a[0])).first; }
    ll determinante(vector<vll> a) { return escalona(a, sz(a)).second; }
    // A x = b; devolve 0, 1 ou 2 (como no gauss real)
    int resolve(vector<vll> a, const vll& b, vll& x) {
        int n = sz(a), m = sz(a[0]);
        for (int i = 0; i < n; i++) a[i].push_back(b[i]);
        int r = escalona(a, m).first;
        for (int i = r; i < n; i++) if (a[i][m]) return 0;   // 0 = c != 0
        x.assign(m, 0);
        for (int i = 0; i < r; i++) {           // pivô de cada linha
            int j = 0;
            while (a[i][j] == 0) j++;
            x[j] = a[i][m];
        }
        return r < m ? 2 : 1;
    }
    // inversa de a (n x n): escalona [a | I]; vazio se singular
    vector<vll> inversa(vector<vll> a) {
        int n = sz(a);
        for (int i = 0; i < n; i++) {
            a[i].resize(2 * n, 0);
            a[i][n + i] = 1;
        }
        if (escalona(a, n).first < n) return {};
        vector<vll> inv(n);
        for (int i = 0; i < n; i++) inv[i] = vll(a[i].begin() + n, a[i].end());
        return inv;
    }
};
