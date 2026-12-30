#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long potencia(long long a, long long b) {
    long long r = 1;
    while (b > 0) {
        if (b % 2 == 1) r = r * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return r;
}

// Como MOD é primo, a^(MOD - 2) é o inverso de a.
long long inverso(long long a) { return potencia(a, MOD - 2); }

int main() {
    int n;
    cin >> n;
    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }
    int k = n / 2;  // pares de parênteses
    vector<long long> fat(n + 1, 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;
    // Número de Catalan: (2k)! / (k! * (k + 1)!)
    cout << fat[n] * inverso(fat[k] * fat[k + 1] % MOD) % MOD << '\n';
}
