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
    int n, m;
    cin >> n >> m;
    // Fila com m maçãs e n - 1 divisórias: escolhe onde ficam as maçãs.
    int total = n + m - 1;
    vector<long long> fat(total + 1, 1);
    for (int i = 1; i <= total; i++) fat[i] = fat[i - 1] * i % MOD;
    cout << fat[total] * inverso(fat[m] * fat[n - 1] % MOD) % MOD << '\n';
}
