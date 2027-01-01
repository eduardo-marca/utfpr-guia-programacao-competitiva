#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e /= 2) {
        if (e % 2 == 1) r = r * b % MOD;
        b = b * b % MOD;
    }
    return r;
}

int main() {
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> pot(n + 1, 1);  // pot[i] = m^i
    for (int i = 1; i <= n; i++) pot[i] = pot[i - 1] * m % MOD;
    long long soma = 0;
    for (int giro = 1; giro <= n; giro++) {
        soma += pot[gcd(giro, n)];  // colares que não mudam com o giro
    }
    cout << soma % MOD * potencia(n, MOD - 2) % MOD << '\n';
}
