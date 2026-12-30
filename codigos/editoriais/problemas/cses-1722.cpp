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
    long long n;
    cin >> n;
    Matriz m = {{1, 1}, {1, 0}};
    // m^n = {{F(n+1), F(n)}, {F(n), F(n-1)}}
    cout << potencia(m, n)[0][1] << '\n';
}
