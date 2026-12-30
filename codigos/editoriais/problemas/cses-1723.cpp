#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;
using Matriz = vector<vector<long long>>;

Matriz multiplica(const Matriz& a, const Matriz& b) {
    int n = a.size();
    Matriz c(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            for (int j = 0; j < n; j++)
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
    return c;
}

Matriz potencia(Matriz a, long long e) {
    int n = a.size();
    Matriz r(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) r[i][i] = 1;  // identidade
    while (e > 0) {
        if (e % 2 == 1) r = multiplica(r, a);
        a = multiplica(a, a);
        e /= 2;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    Matriz g(n, vector<long long>(n, 0));  // g[a][b]: arestas de a para b
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a - 1][b - 1]++;
    }
    cout << potencia(g, k)[0][n - 1] << '\n';
}
