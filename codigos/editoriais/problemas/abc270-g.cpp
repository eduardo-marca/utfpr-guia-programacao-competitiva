#include <bits/stdc++.h>
using namespace std;

long long p;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= p; e > 0; e /= 2) {
        if (e % 2 == 1) r = r * b % p;
        b = b * b % p;
    }
    return r;
}

long long inverso(long long a) { return potencia(a, p - 2); }

// Menor i >= 1 com a^i = y, ou -1 (a e y diferentes de zero).
long long logaritmo(long long a, long long y) {
    long long m = sqrtl(p) + 1;
    vector<pair<long long, long long>> passos;  // (y * a^j, j)
    long long v = y;
    for (long long j = 0; j < m; j++) {
        passos.push_back({v, j});
        v = v * a % p;
    }
    sort(passos.begin(), passos.end());
    long long salto = potencia(a, m), w = 1;
    for (long long i = 1; i <= m; i++) {
        w = w * salto % p;  // a^(i * m)
        // O último par com valor w tem o maior j, e dá o menor i * m - j.
        auto it = upper_bound(passos.begin(), passos.end(),
                              make_pair(w, LLONG_MAX));
        if (it == passos.begin()) continue;
        --it;
        if (it->first == w) return i * m - it->second;
    }
    return -1;
}

long long resolve(long long a, long long b, long long s, long long g) {
    if (s == g) return 0;
    if (a == 0) return g == b ? 1 : -1;
    if (a == 1) {
        if (b == 0) return -1;
        return (g - s + p) % p * inverso(b) % p;
    }
    // Ponto fixo c: c = a * c + b. Então X_i - c = a^i * (s - c).
    long long c = b * inverso(1 - a + p) % p;
    if (s == c || g == c) return -1;
    long long y = (g - c + p) % p * inverso((s - c + p) % p) % p;
    return logaritmo(a, y);
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, b, s, g;
        cin >> p >> a >> b >> s >> g;
        cout << resolve(a, b, s, g) << '\n';
    }
}
