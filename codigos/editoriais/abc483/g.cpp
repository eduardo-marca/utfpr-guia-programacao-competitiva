#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (; e > 0; e /= 2, b = b * b % MOD)
        if (e % 2) r = r * b % MOD;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    vector<pair<int, int>> caso(t);
    int maior = 0;
    for (auto& [n, k] : caso) {
        cin >> n >> k;
        maior = max(maior, n);
    }

    // Fatoriais e inversos dos fatoriais até o maior n
    vector<long long> fat(maior + 1, 1), ifat(maior + 1);
    for (int i = 1; i <= maior; i++) fat[i] = fat[i - 1] * i % MOD;
    ifat[maior] = potencia(fat[maior], MOD - 2);
    for (int i = maior; i > 0; i--) ifat[i - 1] = ifat[i] * i % MOD;
    auto binom = [&](int a, int b) {
        return fat[a] * ifat[b] % MOD * ifat[a - b] % MOD;
    };

    for (auto [n, k] : caso) {
        int resto = n - 2 * k;
        long long soma = 0;
        // m: quantas pessoas estão entre as k melhores dos dois contests
        for (int m = 1; m <= k; m++) {
            int fora = resto + m;  // pessoas que não estão em nenhum dos dois
            long long inv = ifat[fora] * fat[fora - 1] % MOD;  // 1 / fora
            long long media = inv * m % MOD * resto % MOD;
            long long formas = binom(k, m) * binom(n - k, k - m) % MOD;
            soma = (soma + formas * media) % MOD;
        }
        // (n!)^2 / C(n, k) = n! * k! * (n - k)!
        soma = soma * fat[n] % MOD * fat[k] % MOD * fat[n - k] % MOD;
        cout << soma << '\n';
    }
}
