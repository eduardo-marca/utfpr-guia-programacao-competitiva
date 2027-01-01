#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n;
    cin >> n;
    long long dez = 1, nove = 1, oito = 1;  // 10^n, 9^n e 8^n
    for (int i = 0; i < n; i++) {
        dez = dez * 10 % MOD;
        nove = nove * 9 % MOD;
        oito = oito * 8 % MOD;
    }
    long long r = (dez - 2 * nove + oito) % MOD;
    cout << (r + MOD) % MOD << '\n';
}
