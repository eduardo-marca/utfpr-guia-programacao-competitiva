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
        long long n, s, k;
        cin >> n >> s >> k;
        // Procura o menor x com k * x = -s (mod n).
        long long g = gcd(k, n);
        if (s % g != 0) {
            cout << -1 << '\n';
            continue;
        }
        n /= g;
        s /= g;
        k /= g;
        cout << (n - s % n) * inverso(k, n) % n << '\n';
    }
}
