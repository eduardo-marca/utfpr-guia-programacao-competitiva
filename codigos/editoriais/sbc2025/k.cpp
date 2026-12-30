#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2025 K (Knockout, swiss...): a resposta é 2^m, com m = 1 + max de
// w + l - v2(C(w + l, w)), para w < a e l < b. DP nos bits de w e l,
// do menor para o maior. O(60).
int main() {
    const ll MOD = 1000000007, NADA = -1;
    ll a, b;
    cin >> a >> b;
    a--, b--;                              // agora w <= a e l <= b
    // dp[vai-um][w maior que a nos bits vistos][idem para l e b]
    vll dp(8, NADA);
    dp[0] = 0;
    for (int i = 0; i < 60; i++) {
        vll nova(8, NADA);
        for (int e = 0; e < 8; e++)
            for (int x = 0; x < 2 && dp[e] != NADA; x++)
                for (int y = 0; y < 2; y++) {
                    int ba = a >> i & 1, bb = b >> i & 1;
                    int vai = (x + y + (e & 1)) / 2;
                    int ma = x != ba ? x > ba : e >> 1 & 1;
                    int mb = y != bb ? y > bb : e >> 2 & 1;
                    ll& r = nova[vai + 2 * ma + 4 * mb];
                    r = max(r, dp[e] + ((ll)(x + y) << i) - vai);
                }
        dp = nova;
    }
    ll m = 1 + max(dp[0], dp[1]), r = 1;   // w <= a e l <= b
    for (ll p = 2; m > 0; m >>= 1, p = p * p % MOD)
        if (m & 1) r = r * p % MOD;
    cout << r << '\n';
}
