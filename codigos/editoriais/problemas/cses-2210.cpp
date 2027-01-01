#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e /= 2, b = b * b % MOD)
        if (e % 2 == 1) r = r * b % MOD;
    return r;
}

int main() {
    long long n;
    cin >> n;
    long long casas = n * n;
    long long total = potencia(2, casas);        // sem girar
    total += 2 * potencia(2, (casas + 3) / 4);   // 90 e 270 graus
    total += potencia(2, (casas + 1) / 2);       // 180 graus
    cout << total % MOD * potencia(4, MOD - 2) % MOD << '\n';
}
