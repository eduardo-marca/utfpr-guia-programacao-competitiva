#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;

// Final 2025 B (Balanced Balloons): DP na média depois de cada pessoa. A
// partir da K-ésima, a próxima contribuição é única. O(K^2 log K).
int main() {
    const int MOD = 998244353;
    int n, k;
    cin >> n >> k;
    vi dp(k + 1, 1);                               // dp[a]: a média é a
    dp[0] = 0;
    for (int i = 1; i < min(n, k); i++) {
        vi novo(k + 1, 0);
        for (int a = 1; a <= k; a++) {
            if (!dp[a]) continue;
            // i * a + x divisível por i + 1: x = a (mod i + 1)
            int x = (a - 1) % (i + 1) + 1;
            for (; x <= k; x += i + 1) {
                int& r = novo[((ll)i * a + x) / (i + 1)];
                r += dp[a];
                if (r >= MOD) r -= MOD;
            }
        }
        dp = novo;
    }
    ll res = 0;
    for (int x : dp) res += x;
    cout << res % MOD << '\n';
}
