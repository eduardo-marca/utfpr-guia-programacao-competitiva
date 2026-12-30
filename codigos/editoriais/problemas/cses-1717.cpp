#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1'000'000'007;
    int n;
    cin >> n;
    // d[i]: maneiras para i crianças, sem ninguém ficar com o próprio
    vector<long long> d(n + 2);
    d[0] = 1;
    d[1] = 0;
    for (int i = 2; i <= n; i++) d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % MOD;
    cout << d[n] << '\n';
}
