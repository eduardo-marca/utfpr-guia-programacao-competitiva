#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    long long soma = 0, quadrados = 0;  // soma dos A_i e dos A_i^2
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        a %= MOD;
        soma = (soma + a) % MOD;
        quadrados = (quadrados + a * a) % MOD;
    }

    vector<long long> fat(n + 1, 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;
    auto binomial = [&](int a, int b) -> long long {
        if (b < 0 || a < b) return 0;  // cobre K = 1 e N = 1
        return fat[a] * potencia(fat[b] * fat[a - b], MOD - 2) % MOD;
    };

    // Soma de A_i * A_j sobre os pares ordenados com i != j.
    long long pares = (soma * soma - quadrados + MOD) % MOD;
    long long resp = quadrados * binomial(n - 1, k - 1) +
                     pares * binomial(n - 2, k - 2) % MOD;
    cout << resp % MOD << '\n';
}
