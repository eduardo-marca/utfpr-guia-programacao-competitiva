#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long potencia(long long a, long long b) {
    long long r = 1;
    a %= MOD;
    while (b > 0) {
        if (b % 2 == 1) r = r * a % MOD;  // este bit de b está ligado
        a = a * a % MOD;                  // a, a^2, a^4, a^8, ...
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
        long long a, b;
        cin >> a >> b;
        cout << potencia(a, b) << '\n';
    }
}
