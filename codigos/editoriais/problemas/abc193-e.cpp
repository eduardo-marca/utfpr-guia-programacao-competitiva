#include <bits/stdc++.h>
using namespace std;

// Devolve g = mdc(a, b) e preenche x, y com a * x + b * y = g.
long long estendido(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long g = estendido(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// Inverso de a módulo m, com mdc(a, m) = 1.
long long inverso(long long a, long long m) {
    long long x, y;
    estendido(a % m, m, x, y);
    return (x % m + m) % m;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y, p, q;
        cin >> x >> y >> p >> q;
        long long m1 = 2 * (x + y), m2 = p + q;  // períodos
        long long g = gcd(m1, m2), m = m2 / g;
        long long inv = inverso(m1 / g, m);
        long long melhor = LLONG_MAX;
        for (long long a = x; a < x + y; a++) {      // trem parado em B
            for (long long b = p; b < p + q; b++) {  // passageiro acordado
                // Instante = a + m1 * k, e também = b (mod m2).
                if ((b - a) % g != 0) continue;
                long long k = (b - a) / g % m * inv % m;
                if (k < 0) k += m;
                melhor = min(melhor, a + m1 * k);
            }
        }
        if (melhor == LLONG_MAX) cout << "infinity\n";
        else cout << melhor << '\n';
    }
}
