#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

// Menor d >= 1 com 10^d = 1 (mod m), ou 0 se não existe. O(m).
long long ordem(long long m) {
    if (m % 2 == 0 || m % 5 == 0) return 0;
    long long x = 10 % m, d = 1;
    while (x != 1) {
        x = x * 10 % m;
        d++;
    }
    return d;
}

long long potencia(long long base, long long e) {
    long long r = 1;
    for (base %= MOD; e > 0; e /= 2) {
        if (e % 2 == 1) r = r * base % MOD;
        base = base * base % MOD;
    }
    return r;
}

int main() {
    long long a, b, k;
    cin >> a >> b >> k;

    // O número com n noves é 10^n - 1. A divide se, e só se, da | n.
    long long da = ordem(a), db = ordem(b);

    // Escrevendo n = da * t, B divide se, e só se, c | t (c = 0: nunca).
    long long c = db == 0 ? 0 : db / gcd(da, db);

    if (da == 0 || c == 1) {
        cout << -1 << '\n';
    } else {
        // k-ésimo t que não é múltiplo de c: cada bloco de c - 1 valores
        // aceitos é seguido de um múltiplo de c, que é pulado.
        long long t = k;
        if (c > 0) t += (k - 1) / (c - 1);
        long long n = da * t;  // no máximo 2 * 10^18
        cout << (potencia(10, n) - 1 + MOD) % MOD << '\n';
    }
}
