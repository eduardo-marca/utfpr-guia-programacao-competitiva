#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r;
    cin >> l >> r;
    int raiz = sqrtl(r);
    while ((long long)raiz * raiz > r) raiz--;
    while ((long long)(raiz + 1) * (raiz + 1) <= r) raiz++;
    vector<bool> composto(raiz + 1);
    // marca[i] fala do número l + 1 + i: tem um divisor primo até a raiz?
    vector<bool> marca(r - l);
    long long potencias = 0;  // p^2, p^3, ... dentro de (l, r]
    for (long long p = 2; p <= raiz; p++) {
        if (composto[p]) continue;
        for (long long j = p * p; j <= raiz; j += p) composto[j] = true;
        // Primeiro múltiplo de p maior que l, sem marcar o próprio p.
        long long ini = max(p * p, (l / p + 1) * p);
        for (long long j = ini; j <= r; j += p) marca[j - l - 1] = true;
        for (long long q = p; q <= r / p;) {
            q *= p;
            if (q > l) potencias++;
        }
    }
    long long primos = 0;
    for (long long i = 0; i < r - l; i++) {
        if (!marca[i] && l + 1 + i > 1) primos++;
    }
    cout << 1 + primos + potencias << '\n';
}
