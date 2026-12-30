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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX = 1'000'000;
    vector<long long> fat(MAX + 1), inv(MAX + 1);  // inv[i]: inverso de i!
    fat[0] = 1;
    for (int i = 1; i <= MAX; i++) fat[i] = fat[i - 1] * i % MOD;
    inv[MAX] = inverso(fat[MAX]);
    // 1 / (i - 1)! = i / i!
    for (int i = MAX; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;

    int n;
    cin >> n;
    while (n--) {
        int a, b;
        cin >> a >> b;
        cout << fat[a] * inv[b] % MOD * inv[a - b] % MOD << '\n';
    }
}
