#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
typedef array<array<long long, 4>, 4> Matriz;

Matriz operator*(const Matriz& a, const Matriz& b) {
    Matriz c{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
    return c;
}

int main() {
    long long n;
    cin >> n;
    if (n == 1) {
        cout << 2 << '\n';
        return 0;
    }
    // Estado para n colunas: (canto(n), canto(n - 1), 2^n, meio(n))
    array<long long, 4> estado = {6, 1, 4, 0};  // n = 2
    Matriz passo = {{{2, 4, 1, 0},    // canto(n+1)
                     {1, 0, 0, 0},    // canto(n)
                     {0, 0, 2, 0},    // 2^(n+1)
                     {0, 2, 0, 2}}};  // meio(n+1)
    Matriz total{};
    for (int i = 0; i < 4; i++) total[i][i] = 1;
    for (long long e = n - 2; e > 0; e /= 2) {
        if (e % 2) total = total * passo;
        passo = passo * passo;
    }
    long long canto = 0, meio = 0;
    for (int j = 0; j < 4; j++) {
        canto = (canto + total[0][j] * estado[j]) % MOD;
        meio = (meio + total[3][j] * estado[j]) % MOD;
    }
    cout << (4 * canto + 8 * meio) % MOD << '\n';
}
