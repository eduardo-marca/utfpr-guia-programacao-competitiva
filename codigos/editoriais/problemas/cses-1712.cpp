#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

// a^b módulo m.
long long potencia(long long a, long long b, long long m) {
    long long r = 1;
    a %= m;
    while (b > 0) {
        if (b % 2 == 1) r = r * a % m;
        a = a * a % m;
        b /= 2;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        long long a, b, c;
        cin >> a >> b >> c;
        long long expoente = potencia(b, c, MOD - 1);  // módulo p - 1
        cout << potencia(a, expoente, MOD) << '\n';
    }
}
