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
    // Leva (f(s), f(s-1), ..., f(s-5)) a (f(s+1), f(s), ..., f(s-4)).
    Matriz m(6, vector<long long>(6, 0));
    for (int j = 0; j < 6; j++) m[0][j] = 1;      // soma dos seis
    for (int i = 1; i < 6; i++) m[i][i - 1] = 1;  // desloca
    // Começo: f(0) = 1 e f negativo = 0. Então f(n) é a casa [0][0].
    cout << potencia(m, n)[0][0] << '\n';
}
