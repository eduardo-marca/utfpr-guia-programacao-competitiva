#include <bits/stdc++.h>
using namespace std;

// Menor K >= 0 com a^K = b (mod m), ou -1.
long long log_discreto(long long a, long long b, long long m) {
    long long c = 1 % m, passos = 0;  // equação atual: c * a^y = b (mod m)

    // Parte 1: tira os fatores comuns entre a e m.
    while (true) {
        if (c == b) return passos;
        long long g = gcd(a, m);
        if (g == 1) break;
        if (b % g != 0) return -1;
        b /= g;
        m /= g;
        c = c * (a / g % m) % m;
        passos++;
    }

    // Parte 2: y = i * n - j, com 1 <= i <= n e 0 <= j < n.
    long long n = 1;
    while (n * n < m) n++;
    unordered_map<long long, long long> bebe;  // b * a^j -> maior j
    bebe.reserve(2 * n);
    long long v = b, gigante = 1;
    for (int j = 0; j < n; j++) {
        bebe[v] = j;  // um j maior substitui o anterior
        v = v * a % m;
        gigante = gigante * a % m;
    }
    // gigante = a^n
    for (int i = 1; i <= n; i++) {
        c = c * gigante % m;
        auto it = bebe.find(c);
        if (it != bebe.end()) return passos + i * n - it->second;
    }
    return -1;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y, m;
        cin >> x >> y >> m;
        cout << log_discreto(x, y, m) << '\n';
    }
}
